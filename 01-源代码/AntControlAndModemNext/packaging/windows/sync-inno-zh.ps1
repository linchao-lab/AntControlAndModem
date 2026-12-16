# Copy bundled ChineseSimplified.isl for CPack / ISCC (Windows FS is case-insensitive)
param(
    [string]$SourceRoot = ""
)

$ErrorActionPreference = "Stop"
if (-not $SourceRoot) {
    $SourceRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
}
$src = Join-Path $SourceRoot "packaging/windows/languages/ChineseSimplified.isl"
if (-not (Test-Path -LiteralPath $src)) {
    throw "Missing ChineseSimplified.isl: $src"
}
$innoLang = Join-Path ${env:ProgramFiles(x86)} "Inno Setup 6\Languages"
if (-not (Test-Path -LiteralPath $innoLang)) {
    throw "Inno Setup 6 Languages folder not found"
}
try {
    Copy-Item -LiteralPath $src -Destination (Join-Path $innoLang "ChineseSimplified.isl") -Force
    Write-Host "    synced ChineseSimplified.isl -> Inno Languages"
} catch {
    Write-Warning "Could not copy ChineseSimplified.isl into Inno Setup Languages. The installer script uses the repo copy directly."
}
