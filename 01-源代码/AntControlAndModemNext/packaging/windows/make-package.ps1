# Windows installer: CPack + Inno Setup 6, same flow as GCSPlatform.
param(
    [string]$BuildRel = "build/native",
    [string]$QtRoot = "E:\lin_workspace\.toolchain\Qt",
    [string]$OutDir = "",
    [switch]$SkipBuild
)

$ErrorActionPreference = "Stop"
$ScriptDir = $PSScriptRoot
$SourceRoot = (Resolve-Path (Join-Path $ScriptDir "../..")).Path
$createdDrive = $null
$oldPath = $env:Path
$previous = Get-Location

function Get-SubstTarget([string]$Drive) {
    $line = @(subst) | Where-Object { $_ -like "$Drive\*" } | Select-Object -First 1
    if (-not $line) { return $null }
    if ($line -match '=>\s*(.+)$') { return $Matches[1].Trim() }
    return $null
}

function Publish-Installer {
    param(
        [string]$SourceExe,
        [string]$TargetDir,
        [string]$SetupName
    )

    $canonical = Join-Path $TargetDir $SetupName
    $staging = "$canonical.staging"
    $latestTxt = Join-Path $TargetDir "INSTALLER-LATEST.txt"
    Copy-Item -LiteralPath $SourceExe -Destination $staging -Force

    $published = $null
    try {
        if (Test-Path -LiteralPath $canonical) {
            Remove-Item -LiteralPath $canonical -Force
        }
        Move-Item -LiteralPath $staging -Destination $canonical -Force
        $published = $canonical
    } catch {
        if (Test-Path -LiteralPath $staging) {
            Remove-Item -LiteralPath $staging -Force -ErrorAction SilentlyContinue
        }
        $stamp = Get-Date -Format "yyyyMMdd-HHmmss"
        $published = Join-Path $TargetDir ($SetupName -replace '\.exe$', "-$stamp.exe")
        Copy-Item -LiteralPath $SourceExe -Destination $published -Force
        Write-Warning "Cannot overwrite $SetupName (file in use). Wrote: $(Split-Path -Leaf $published)"
    }

    if ($published -eq $canonical) {
        Get-ChildItem -LiteralPath $TargetDir -Filter ($SetupName -replace '\.exe$', '-*.exe') -File -ErrorAction SilentlyContinue |
            Remove-Item -Force -ErrorAction SilentlyContinue
    }

    $latestLines = @(
        'Use this patched installer (zh wizard, upgrade prompt, desktop shortcut on):'
        ''
        $published
        ''
        ('Built: ' + (Get-Date -Format 'yyyy-MM-dd HH:mm:ss'))
    )
    $utf8 = New-Object System.Text.UTF8Encoding $false
    [IO.File]::WriteAllLines($latestTxt, $latestLines, $utf8)
    return $published
}

try {
    $workRoot = $SourceRoot
    if ($SourceRoot -match '[^\x00-\x7F]') {
        $cache = Join-Path $SourceRoot "$BuildRel/CMakeCache.txt"
        $preferred = $null
        if (Test-Path -LiteralPath $cache) {
            $hit = Select-String -Path $cache -Pattern '^CMAKE_HOME_DIRECTORY:INTERNAL=([A-Za-z]):'
            if ($hit) { $preferred = $hit.Matches[0].Groups[1].Value + ':' }
        }
        $letters = @()
        if ($preferred) { $letters += $preferred }
        foreach ($extra in (90..68 | ForEach-Object { "$([char]$_):" })) {
            if ($letters -notcontains $extra) { $letters += $extra }
        }
        $mapped = $false
        foreach ($drive in $letters) {
            $target = Get-SubstTarget $drive
            if ($target -and ($target.TrimEnd('\') -ieq $SourceRoot.TrimEnd('\'))) {
                $workRoot = "$drive\"
                $mapped = $true
                break
            }
            if (-not (Test-Path -LiteralPath "$drive\")) {
                & subst.exe $drive $SourceRoot
                if ($LASTEXITCODE) { throw "subst $drive failed" }
                $createdDrive = $drive
                $workRoot = "$drive\"
                $mapped = $true
                break
            }
        }
        if (-not $mapped) { throw "No free drive letter for the non-ASCII source path" }
    }

    $CmakeExe = "C:\Program Files\CMake\bin\cmake.exe"
    $CtestExe = "C:\Program Files\CMake\bin\ctest.exe"
    $CpackExe = "C:\Program Files\CMake\bin\cpack.exe"
    if (-not (Test-Path -LiteralPath $CmakeExe)) { throw "cmake not found: $CmakeExe" }
    if (-not (Test-Path -LiteralPath $CpackExe)) { throw "cpack not found: $CpackExe" }

    $env:Path = "$QtRoot\Tools\mingw1310_64\bin;$QtRoot\bin;$oldPath"
    Set-Location -LiteralPath $workRoot

    if (-not $SkipBuild) {
        $configureArgs = @('--preset','windows-mingw',"-DCMAKE_PREFIX_PATH=$QtRoot",'-S','.','-B',$BuildRel)
        $cachePath = Join-Path $workRoot "$BuildRel/CMakeCache.txt"
        if (Test-Path -LiteralPath $cachePath) {
            $source = (Get-Location).Path.Replace('\','/').TrimEnd('/')
            $cachedLine = Select-String -Path $cachePath -Pattern '^CMAKE_HOME_DIRECTORY:INTERNAL=(.*)'
            $cached = $cachedLine.Matches.Groups[1].Value.Trim().TrimEnd('/')
            if ($source -ne $cached) { $configureArgs += '--fresh' }
        }
        Write-Host "==> configure $workRoot"
        & $CmakeExe @configureArgs
        if ($LASTEXITCODE) { throw "Configure failed" }
        Write-Host "==> build"
        & $CmakeExe --build $BuildRel -j 6
        if ($LASTEXITCODE) { throw "Build failed" }
        Write-Host "==> test"
        & $CtestExe --test-dir $BuildRel --output-on-failure
        if ($LASTEXITCODE) { throw "Tests failed" }
    }

    $BuildDir = (Resolve-Path -LiteralPath (Join-Path $workRoot $BuildRel)).Path
    $deployExe = Join-Path $BuildDir "deploy\AntControlAndModemNext.exe"
    $qtCore = Join-Path $BuildDir "deploy\Qt6Core.dll"
    if (-not (Test-Path -LiteralPath $deployExe)) {
        throw "Deployed exe not found. Build first: $deployExe"
    }
    if (-not (Test-Path -LiteralPath $qtCore)) {
        throw "Qt runtime not found. windeployqt did not stage $qtCore"
    }

    & (Join-Path $ScriptDir "sync-inno-zh.ps1") -SourceRoot $workRoot

    $Iscc = @(
        "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe",
        "$env:ProgramFiles\Inno Setup 6\ISCC.exe"
    ) | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
    if (-not $Iscc) {
        throw "Inno Setup 6 not found. Install: winget install JRSoftware.InnoSetup"
    }
    $env:CPACK_INNOSETUP_EXECUTABLE = $Iscc

    if (-not $OutDir) {
        $RepoRoot = (Resolve-Path (Join-Path $SourceRoot "../..")).Path
        $OutDir = Join-Path $RepoRoot "04-安装包"
    }
    New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

    Write-Host "==> CPack Inno Setup (build dir: $BuildDir)"
    Push-Location -LiteralPath $BuildDir
    try {
        & $CpackExe -G INNOSETUP -C Release
        $IssItem = Get-ChildItem -LiteralPath (Join-Path $BuildDir "_CPack_Packages") -Filter ISScript.iss -Recurse -ErrorAction SilentlyContinue |
            Select-Object -First 1
        if (-not $IssItem) { throw "cpack did not generate ISScript.iss (exit $LASTEXITCODE)" }
        $Iss = $IssItem.FullName

        & (Join-Path $ScriptDir "patch-inno-iss.ps1") -IssPath $Iss

        $issText = [IO.File]::ReadAllText($Iss)
        if ($issText -notmatch 'AppVersion=(\d+\.\d+\.\d+)') {
            throw "Could not read AppVersion from ISScript.iss"
        }
        $pkgVer = $Matches[1]

        Write-Host "==> ISCC (patched ISS, version $pkgVer)"
        & $Iscc "/DSTATION_PKG_VERSION=$pkgVer" $Iss
        if ($LASTEXITCODE -ne 0) { throw "ISCC failed with exit $LASTEXITCODE" }

        $InnoOutDir = Split-Path -Parent $Iss
        if ($issText -match 'OutputBaseFilename=([^\r\n]+)') {
            $setupName = $Matches[1].Trim() + ".exe"
        } else {
            $setupName = "GainsatStationControl-$pkgVer-Setup-win64.exe"
        }
        $SetupExe = Join-Path $InnoOutDir $setupName
        if (-not (Test-Path -LiteralPath $SetupExe)) {
            throw "Patched installer not found: $SetupExe"
        }

        Get-ChildItem -LiteralPath $BuildDir -Filter "*-Setup-win64.exe" -File -ErrorAction SilentlyContinue |
            Remove-Item -Force -ErrorAction SilentlyContinue

        $Dest = Publish-Installer -SourceExe $SetupExe -TargetDir $OutDir -SetupName $setupName
        Write-Host "==> done (patched installer)"
        Write-Host "    installer: $Dest"
    } finally {
        Pop-Location
    }
} finally {
    Set-Location -LiteralPath $previous
    $env:Path = $oldPath
    if ($createdDrive) { & subst.exe $createdDrive /D | Out-Null }
}
