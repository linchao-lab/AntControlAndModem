# Patch CPack-generated ISScript.iss before ISCC (zh wizard, always-on desktop shortcut)
param(
    [Parameter(Mandatory = $true)]
    [string]$IssPath,
    [string]$ExeName = "AntControlAndModemNext.exe"
)

$ErrorActionPreference = "Stop"
if (-not (Test-Path -LiteralPath $IssPath)) {
    throw "ISS not found: $IssPath"
}

$text = [IO.File]::ReadAllText($IssPath)

$text = [regex]::Replace($text, '(?m)^Name: "english"; MessagesFile: "compiler:Default\.isl"\r?\n', '')
$text = [regex]::Replace($text, '(?m)^\[Languages\]\r?\n(?=\[)', '')

$text = $text -replace '(?m)^UsePreviousAppDir=yes\r?\n', "UsePreviousAppDir=no`r`n"
$text = $text -replace '(?m)^UsePreviousTasks=yes\r?\n', "UsePreviousTasks=no`r`n"
if ($text -notmatch '(?m)^UsePreviousAppDir=') {
    $text = $text -replace '(?m)^(\[Setup\]\r?\n)', ('${1}' + "UsePreviousAppDir=no`r`n")
}
if ($text -notmatch '(?m)^UsePreviousTasks=') {
    $text = $text -replace '(?m)^(UsePreviousAppDir=no\r?\n)', ('${1}' + "UsePreviousTasks=no`r`n")
}

if ($text -notmatch '(?m)^Uninstallable=') {
    $uninstallSetup = "Uninstallable=yes`r`nCreateUninstallRegKey=yes`r`n"
    $text = $text -replace '(?m)^(\[Setup\]\r?\n)', ('${1}' + $uninstallSetup)
}

$appMatch = [regex]::Match($text, '(?m)^AppName=([^\r\n]+)')
if (-not $appMatch.Success) {
    throw "AppName missing from ISScript.iss"
}
$appName = $appMatch.Groups[1].Value.Trim()

if ($text -notmatch '(?m)^UninstallDisplayIcon=') {
    $text = $text -replace '(?m)^UninstallDisplayName=',
        ("UninstallDisplayIcon=`"{app}\bin\$ExeName,0`"`r`nUninstallDisplayName=")
}

$uninstallIconLine = 'Name: "{group}\{cm:UninstallProgram,' + $appName + '}"; Filename: "{uninstallexe}"' + "`r`n"
$text = [regex]::Replace($text, '\{cm:UninstallProgram,[^}]*\}', ('{cm:UninstallProgram,' + $appName + '}'))
if ($text -notmatch '\{uninstallexe\}') {
    $text = $text -replace '(?m)(^\[Icons\]\r?\n)', ('$1' + $uninstallIconLine)
}

$text = $text -replace '(?m)^AllowNoIcons=yes\r?\n', "AllowNoIcons=no`r`n"
$desktopLine = '$1' + "`r`n"
$text = $text -replace '(Name: "\{autodesktop\}\\[^"]+"; Filename: "[^"]+"); Tasks: desktopicon\r?\n', $desktopLine
$text = $text -replace '(?m)^\[Tasks\]\r?\nName: "desktopicon";[^\r\n]*\r?\n', ''

$utf8 = New-Object System.Text.UTF8Encoding $false
[IO.File]::WriteAllText($IssPath, $text, $utf8)
Write-Host "    patched: $IssPath"
