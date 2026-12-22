# =============================================================================
# CMSDK GPIO Renode Launcher
# ARM Cortex-M4F | Renode
#
# Author: Syed Zakria Ibrahim
# =============================================================================

$ErrorActionPreference = "Stop"

# Resolve project paths.
$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$RenodeExe = "C:\Program Files\Renode\renode.exe"
$PlatformSource = Join-Path $ProjectRoot "renode\cmsdk_gpio.repl"
$PeripheralModel = Join-Path $ProjectRoot "renode\cmsdk_gpio.py"
$Firmware = Join-Path $ProjectRoot "build\cmsdk_gpio.elf"
$BuildDirectory = Join-Path $ProjectRoot "build"
$TemporaryPlatform = Join-Path $BuildDirectory "cmsdk_gpio.generated.repl"

# Validate required files.
$RequiredFiles = @($RenodeExe, $PlatformSource, $PeripheralModel, $Firmware)

foreach ($File in $RequiredFiles) {
    if (-not (Test-Path -LiteralPath $File -PathType Leaf)) {
        throw "Required file not found: $File"
    }
}

# Ensure the build directory exists.
New-Item -ItemType Directory -Path $BuildDirectory -Force | Out-Null

# Read the portable platform description.
$PlatformContent = Get-Content -LiteralPath $PlatformSource -Raw

# Replace the Python peripheral filename with its absolute project path.
$PythonPath = $PeripheralModel.Replace("\", "/")
$PlatformContent = [regex]::Replace(
    $PlatformContent,
    '(?m)^\s*filename:\s*".*"\s*$',
    "    filename: `"$PythonPath`""
)

if ($PlatformContent -notmatch [regex]::Escape($PythonPath)) {
    throw "Could not configure the Python peripheral model path."
}

# Generate a temporary platform description.
Set-Content -LiteralPath $TemporaryPlatform -Value $PlatformContent -Encoding UTF8

Write-Host ""
Write-Host "========== CMSDK GPIO RENODE SIMULATION ==========" -ForegroundColor Cyan
Write-Host "Project:  $ProjectRoot"
Write-Host "Firmware: $Firmware"
Write-Host ""

try {
    # Start Renode with the generated platform and load the firmware.
    & $RenodeExe --console --execute "mach create; machine LoadPlatformDescription @$TemporaryPlatform; sysbus LoadELF @$Firmware"

    if ($LASTEXITCODE -ne 0) {
        throw "Renode exited with code $LASTEXITCODE."
    }
}
finally {
    # Remove the generated platform description.
    if (Test-Path -LiteralPath $TemporaryPlatform) {
        Remove-Item -LiteralPath $TemporaryPlatform -Force
    }
}
