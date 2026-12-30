# Creates a driver or middleware with its demo app, or a plain app, from templates.
# Called by: .\run.ps1 new <drv|mw|app> <name> [group]
param([string]$Layer, [string]$Name, [string]$Group)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot

if ($Layer -notin 'drv', 'mw', 'app' -or $Name -cnotmatch '^[a-z][a-z0-9_]*$' `
        -or ($Group -and $Group -cnotmatch '^[a-z][a-z0-9_]*$')) {
    Write-Host 'Usage: .\run.ps1 new <drv|mw|app> <name> [group]   (lower case, digits, _ )' -ForegroundColor Red
    exit 1
}

$module = "${Layer}_$Name"
$guard = $module.ToUpper() + '_H'

function Write-Source([string]$Path, [string]$Text) {
    New-Item -ItemType Directory -Force (Split-Path $Path) | Out-Null
    [IO.File]::WriteAllText($Path, $Text.Replace("`r`n", "`n").TrimStart("`n") + "`n")
    Write-Host "created $($Path.Substring($root.Length + 1))"
}

$appName = if ($Layer -eq 'app') { $module } else { "app_$module" }
$folder = @{ drv = 'driver'; mw = 'middleware'; app = 'app' }[$Layer]
if (-not $Group) { $Group = @{ drv = 'peripheral'; mw = 'service'; app = 'example' }[$Layer] }
$appGroup = @{ drv = 'driver'; mw = 'middleware'; app = $Group }[$Layer]
$moduleDir = Join-Path $root "$folder\$Group\$module"
$appDir = Join-Path $root "app\$appGroup\$appName"
# Names are unique in the whole project, whatever the group.
foreach ($pattern in "$folder\*\$module", "app\*\$appName") {
    $existing = @(Get-Item (Join-Path $root $pattern))
    if ($existing) { Write-Host "$($existing[0].FullName) already exists" -ForegroundColor Red; exit 1 }
}

$requires = 'mw_console'
$include = ''
$init = ''
if ($Layer -ne 'app') {
    $requires = "$module mw_console"
    $include = "#include `"$module.h`"`n"
    $init = @"

    const ${module}_config_t config = { 0 };
    status = ${module}_init(&config);
    configASSERT(status == STATUS_OK);
"@
    $function = if ($Layer -eq 'drv') { 'add_driver' } else { 'add_middleware' }

    Write-Source "$moduleDir\CMakeLists.txt" "$function($module)"
    Write-Source "$moduleDir\$module.h" @"
#ifndef $guard
#define $guard

#include "status.h"

typedef struct {
    int unused;     /* TODO: settings */
} ${module}_config_t;

status_t ${module}_init(const ${module}_config_t *config);

#endif
"@
    Write-Source "$moduleDir\$module.c" @"
#include "$module.h"

#include <stddef.h>

status_t ${module}_init(const ${module}_config_t *config)
{
    if (config == NULL) {
        return STATUS_INVALID_ARG;
    }
    /* TODO */
    return STATUS_OK;
}
"@
    $ported = ''
    if ($Group -eq 'port') {
        $ported = @"


## Ported from ESP-IDF

- Version: TODO
- Files: TODO
- Changes: TODO
- Left out: TODO
"@
    }
    Write-Source "$moduleDir\README.md" @"
# $module

TODO: what it does.

- Demo: ``$appName``$ported
"@
}

Write-Source "$appDir\CMakeLists.txt" "add_app($appName REQUIRES $requires)"
Write-Source "$appDir\$appName.c" @"
/* TODO: what this example shows. */
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "mw_console.h"
$include
#define TASK_STACK  1024    /* words */

static void main_task(void *arg)
{
    (void)arg;

    for (;;) {
        mw_console_printf("$appName running\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    const mw_console_config_t console = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = mw_console_init(&console);
    configASSERT(status == STATUS_OK);
$init
    const BaseType_t ok = xTaskCreate(main_task, "main", TASK_STACK, NULL, 2, NULL);
    configASSERT(ok == pdPASS);
    vTaskStartScheduler();
    configASSERT(0);
    return 0;
}
"@
Write-Host "Next: .\run.ps1 build $appName"
