param([string]$QtRoot = "E:\lin_workspace\.toolchain\Qt", [switch]$Deploy)
$ErrorActionPreference="Stop"
$oldPath=$env:Path
$drive=$null
Push-Location
try {
    # MinGW moc cannot handle this workspace's non-ASCII paths.
    if ($PSScriptRoot -match '[^\x00-\x7F]') {
        $drive=90..68 | ForEach-Object { "$([char]$_):" } | Where-Object { !(Test-Path "$_\") } | Select-Object -First 1
        if (!$drive) { throw "No free drive letter" }
        subst.exe $drive $PSScriptRoot
        if ($LASTEXITCODE) { $drive=$null; throw "subst failed" }
        Set-Location "$drive\"
    } else { Set-Location $PSScriptRoot }
    $env:Path="$QtRoot\Tools\mingw1310_64\bin;$QtRoot\bin;$oldPath"
    $configureArgs=@('--preset','windows-mingw',"-DCMAKE_PREFIX_PATH=$QtRoot",'-S','.', '-B','build/native')
    if (Test-Path 'build/native/CMakeCache.txt') {
        $source=(Get-Location).Path.Replace('\','/').TrimEnd('/')
        $cached=(Select-String -Path 'build/native/CMakeCache.txt' -Pattern '^CMAKE_HOME_DIRECTORY:INTERNAL=(.*)').Matches.Groups[1].Value.TrimEnd('/')
        if ($source -ne $cached) { $configureArgs+='--fresh' }
    }
    cmake @configureArgs
    if ($LASTEXITCODE) { throw "Configure failed" }
    cmake --build build/native -j 6
    if ($LASTEXITCODE) { throw "Build failed" }
    ctest --test-dir build/native --output-on-failure
    if ($LASTEXITCODE) { throw "Tests failed" }
    if ($Deploy) {
        New-Item -ItemType Directory -Path dist -Force | Out-Null
        Copy-Item build/native/AntControlAndModemNext.exe dist/
        foreach ($name in 'ThisConfig.ini','AntConfig.ini') {
            if (!(Test-Path "dist/$name")) { Copy-Item $name dist/ }
        }
        windeployqt --release --no-translations --compiler-runtime --qmldir apps/shell/qml dist/AntControlAndModemNext.exe
        if ($LASTEXITCODE) { throw "Deployment failed" }
    }
} finally {
    Pop-Location
    if ($drive) { subst.exe $drive /D }
    $env:Path=$oldPath
}
