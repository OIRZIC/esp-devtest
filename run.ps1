# .\run.ps1 list                           list the apps
# .\run.ps1 build app_blink                compile one app, or all: build all
# .\run.ps1 ram app_blink -Port COM7       load into RAM and run (lost on reset)
# .\run.ps1 flash app_blink -Port COM7     write to flash and run
# .\run.ps1 monitor -Port COM7             show serial output, Ctrl+C to quit
# .\run.ps1 new mw button                  create a module and its demo (drv, mw or app)
# .\run.ps1 new drv i2c port               same, in the group folder driver\port
# .\run.ps1 clean
[CmdletBinding(PositionalBinding = $false)]
param(
    [Parameter(Position = 0)]
    [ValidateSet('list', 'build', 'ram', 'flash', 'monitor', 'new', 'clean')]
    [string]$Action = 'list',
    [Parameter(Position = 1)]
    [string]$Target,
    [Parameter(Position = 2)]
    [string]$Name,
    [Parameter(Position = 3)]
    [string]$Group,
    [string]$Port = 'COM7'
)
$ErrorActionPreference = 'Stop'
$build = Join-Path $PSScriptRoot 'build'
$python = Join-Path $PSScriptRoot '.venv\Scripts\python.exe'
$appDirs = @(Get-ChildItem (Join-Path $PSScriptRoot 'app\*\app_*') -Directory)
$apps = @($appDirs | ForEach-Object Name)

function Stop-WithMessage([string]$Message) { Write-Host $Message -ForegroundColor Red; exit 1 }
function Assert-Success { if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE } }

function Assert-App {
    if ($apps -notcontains $Target) {
        Stop-WithMessage "Unknown app '$Target'. Apps: $($apps -join ', ')"
    }
}

function Assert-Python {
    if (-not (Test-Path $python)) {
        Stop-WithMessage 'Run .\setup.ps1 first: it installs esptool into .venv.'
    }
}

function Invoke-Build([string]$BuildTarget) {
    if (-not (Test-Path (Join-Path $build 'build.ninja'))) {
        cmake -S $PSScriptRoot -B $build -G Ninja "-DCMAKE_TOOLCHAIN_FILE=$PSScriptRoot\cmake\esp32-toolchain.cmake"
        Assert-Success
    }
    cmake --build $build --target $BuildTarget
    Assert-Success
}

function Invoke-Esptool {
    & $python -m esptool --chip esp32 @args
    Assert-Success
}

# Builds the app and returns the path of its image.
function New-Image {
    Invoke-Build $Target | Out-Host
    $group = ($appDirs | Where-Object Name -eq $Target).Parent.Name
    $base = Join-Path $build "app\$group\$Target\$Target"
    Invoke-Esptool elf2image --flash-mode dio --flash-freq 40m --flash-size 4MB -o "$base.bin" "$base.elf" | Out-Host
    "$base.bin"
}

switch ($Action) {
    'list' { $apps }
    'build' {
        if ($Target -ne 'all') { Assert-App }
        Invoke-Build $Target
    }
    'ram' {
        Assert-App; Assert-Python
        $bin = New-Image
        Invoke-Esptool --port $Port --no-stub --after no-reset load-ram $bin
        & $python "$PSScriptRoot\tools\monitor.py" $Port
    }
    'flash' {
        Assert-App; Assert-Python
        $bin = New-Image
        # 0x1000 is where the ESP32 ROM looks for the first image.
        Invoke-Esptool --port $Port --baud 460800 write-flash 0x1000 $bin
        & $python "$PSScriptRoot\tools\monitor.py" $Port --reset
    }
    'monitor' { Assert-Python; & $python "$PSScriptRoot\tools\monitor.py" $Port }
    'new' { & "$PSScriptRoot\tools\new_module.ps1" -Layer $Target -Name $Name -Group $Group }
    'clean' { if (Test-Path $build) { Remove-Item -Recurse -Force $build } }
}
