# Installs the free AlphaCode agent for the current Windows user.
# No administrator rights, API key, paid provider, or machine-wide setting is required.
$ErrorActionPreference = "Stop"

$installerUrl = "https://raw.githubusercontent.com/dragonked2/alphacode/main/scripts/install.ps1"
$tempInstaller = Join-Path $env:TEMP "alphacode-install.ps1"

Write-Host "Downloading the official AlphaCode installer..."
Invoke-WebRequest -Uri $installerUrl -OutFile $tempInstaller

Write-Host "Reviewing installer source location: $installerUrl"
$installer = [scriptblock]::Create((Get-Content -Raw -Path $tempInstaller))
& $installer

$alpha = Join-Path $env:LOCALAPPDATA "Programs\alphacode\bin\alphacode.exe"
if (-not (Test-Path $alpha)) {
    $command = Get-Command alphacode -ErrorAction SilentlyContinue
    if ($command) { $alpha = $command.Source }
}
if (-not (Test-Path $alpha)) {
    throw "AlphaCode installation could not be verified. No project files were changed."
}

Write-Host "Installed executable: $alpha"
& $alpha --version
if ($LASTEXITCODE -ne 0) { throw "AlphaCode version check failed." }

Write-Host "Running AlphaCode environment diagnostics..."
& $alpha doctor
if ($LASTEXITCODE -ne 0) { throw "AlphaCode doctor reported a setup problem." }

Write-Host ""
Write-Host "Installation verified. The built-in free model is the intended default; do not run 'alphacode login' or add API keys."
Write-Host "If your GitHub Actions runner is installed as a Windows service, restart that runner service so it inherits the updated user PATH."
Write-Host "Then re-run a failed package workflow or wait for the next failed UE 5.8 package run."
