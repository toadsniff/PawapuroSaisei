# Windows PowerShell 5.1 launcher for an existing WSL developer environment.
param([string]$Rom)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (Test-Path -LiteralPath (Join-Path $root 'win')) { throw 'Keep the existing build. Extract into a fresh folder first.' }
if (-not $Rom) {
    Add-Type -AssemblyName System.Windows.Forms
    $picker = New-Object System.Windows.Forms.OpenFileDialog
    $picker.Filter = 'Japanese revision 0 (*.z64)|*.z64'
    if ($picker.ShowDialog() -ne 'OK') { return }
    $Rom = $picker.FileName
}
$gameFile = (Resolve-Path -LiteralPath $Rom).Path
if ((Get-FileHash -LiteralPath $gameFile -Algorithm SHA256).Hash -ne 'a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f') { throw 'Select game 6 Japanese revision 0.' }
$buildFile = Join-Path $PSScriptRoot 'build-preview.sh'
$linuxBuild = & wsl.exe --exec wslpath -a ($buildFile.Replace('\','/'))
if ($LASTEXITCODE -ne 0) { throw 'WSL could not access the build folder.' }
$linuxRom = & wsl.exe --exec wslpath -a ($gameFile.Replace('\','/'))
if ($LASTEXITCODE -ne 0) { throw 'WSL could not access the game image.' }
& wsl.exe --exec bash $linuxBuild $linuxRom
if ($LASTEXITCODE -ne 0) { throw 'Build failed. Keep the Linux build folder for troubleshooting.' }
Write-Host 'Start the preview with scripts\Demo.cmd or open win\PP6-Diagnostic.exe for manual control.'
