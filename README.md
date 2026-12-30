# esp32-base

FreeRTOS V11.3.1 (LTS) running bare-metal on the ESP32, without the ESP-IDF framework.
Each `app_*` folder in `app/` is an example that builds into its own `.elf` file.

Parts of ESP-IDF will be ported by hand into this project step by step.
See [Porting from ESP-IDF](#porting-from-esp-idf).

## Requirements

- CMake, Ninja, Python 3
- Zephyr SDK in your home folder (only its `xtensa-espressif_esp32_zephyr-elf` compiler is used).
  If it is somewhere else, set `ESP32_GCC_DIR` to the compiler's `bin` folder.
- `esptool`: run `.\setup.ps1` once to install it into `.venv`

## Usage

```powershell
.\run.ps1 list
.\run.ps1 build all
.\run.ps1 ram app_blink -Port COM7      # load into RAM and run, flash is not written
.\run.ps1 flash app_blink -Port COM7    # write to flash at 0x1000 and run
.\run.ps1 monitor -Port COM7            # Ctrl+C to quit
.\run.ps1 new mw button                 # create mw_button and its demo app_mw_button
.\run.ps1 new drv i2c port              # same for a driver ported from ESP-IDF
```

| App | What it shows |
|---|---|
| `app_blink` | Two tasks and a queue blinking an LED |
| `app_drv_gpio` | GPIO write and read, BOOT button |
| `app_drv_uart` | Echoes what you type, received by interrupt |
| `app_drv_timer` | Timer interrupt; checks the CPU clock and the FreeRTOS tick |
| `app_mw_console` | Three tasks printing at once without mixing lines |

## Layers

| Layer | Purpose | May use |
|---|---|---|
| `app/` | Application logic, task creation | `middleware`, `bsp` |
| `middleware/` | Reusable services | `driver`, other middleware |
| `bsp/` | Pins and startup for each board | `driver` |
| `driver/` | Registers, interrupts | other drivers, `platform` |
| `platform/` | FreeRTOS, startup, linker script, fault reporting, `status.h` | |

- Every layer may use FreeRTOS and `status.h`. Only `driver` can see the registers
  (`platform/device/regs/`, one header per peripheral).
- Only the `app_drv_*` demos may call drivers directly.
- Middleware does not hard-code pin or UART numbers: the app takes them from `bsp_board.h` and
  passes them in through the config.
- Middleware headers do not include driver headers.
- Every middleware must have a demo named `app_mw_<name>`.

CMake helps enforce these rules: a wrong name, a forbidden dependency or a missing demo stops the
configure step, and including a header from a layer that is out of reach is a compile error.

## Folders

`app/`, `middleware/` and `driver/` are split into groups, and each module has its own folder:
`<layer>/<group>/<module>/`.

```text
app/
  example/       general examples
  driver/        app_drv_*: driver demos
  middleware/    app_mw_*: middleware demos
middleware/
  service/       written for this project
  port/          ported from ESP-IDF (created with the first port)
bsp/
  bsp_<board>/
driver/
  system/        chip-level: interrupts, watchdogs
  peripheral/    GPIO, UART, timers
  port/          ported from ESP-IDF
platform/
  common/  device/  fault/  freertos/  linker/  startup/
```

Groups only sort the files: layer rules, module names and `#include` lines do not depend on them.
Module names must be unique across all groups.

## Naming

| Item | Format | Example |
|---|---|---|
| Folder, file, target | `<layer>_<name>` | `drv_uart/drv_uart.c` |
| Public function | `<layer>_<name>_<verb>` | `mw_console_init()` |
| Type | `<layer>_<name>_..._t` | `drv_gpio_config_t` |
| Public macro or constant | `<LAYER>_<NAME>_...` | `BSP_LED_GPIO` |
| Static variable | `s_...` | `s_queue` |
| Static function | no layer prefix | `write_text()` |

- Prefixes: `app_`, `mw_`, `drv_`, `bsp_`.
- Verbs: `init`, `deinit`, `start`, `stop`, `read`, `write`, `set`, `get`, `flush`.
- Functions that can fail return `status_t`. Functions that may be called from an interrupt end in
  `_from_isr`.
- `init` takes a `const <module>_config_t *`.
- Do not put calls with side effects inside `configASSERT()`.

## Extending

- **Add a module:** run `.\run.ps1 new drv|mw|app <name> [group]`, then list its dependencies under
  `REQUIRES` in the module's `CMakeLists.txt`.
- **Change the board:** create `bsp/bsp_<board>/` with a `bsp_board.h` that has the same function
  and macro names, then configure with `-DBOARD=bsp_<board>`.
- **Update the kernel:** copy the new LTS release over `platform/freertos/kernel/` (only the files
  already there). If the TCB layout has changed, the build fails and points to what needs fixing in
  `asm-offsets.h`.
- Do not edit `platform/freertos/kernel/` or `platform/device/xtensa-hal/` directly.

## Porting from ESP-IDF

ESP-IDF is the reference, not a dependency: port one part at a time and rewrite it to fit this
project instead of copying whole components.

- **Place it by layer:** register and interrupt code goes in `driver/port/`, reusable services in
  `middleware/port/`, and startup or CPU code in `platform/`. Code written from scratch for this
  project goes in the other groups.
- **Start from the template:** `.\run.ps1 new drv|mw <name> port` creates the module, its demo and a
  README with the porting notes to fill in.
- **Follow this project's API:** use the naming above, `status_t` instead of `esp_err_t`, and a
  config struct instead of Kconfig options.
- **Check the FreeRTOS calls:** ESP-IDF uses its own dual-core FreeRTOS. Replace its additions, such
  as `xTaskCreatePinnedToCore()` and `portMUX_TYPE` spinlocks, and convert task stack sizes from
  bytes to words.
- **Record the source:** keep the copyright and license header of any code taken from ESP-IDF, and
  note the ESP-IDF version, original files and changes in the module's README.
- **Finish with a demo:** a part is done when its demo app runs on the board. Update the app table
  and the limitations below if they change.

## Limitations

- Single core only (core 0); this port does not support SMP.
- The CPU clock is fixed at 240 MHz (APB 80 MHz). The board must have a 40 MHz crystal, and chips
  rated for 160 MHz are not supported.
- All code and data are in RAM: 128 KB for code, 192 KB for data (including a 96 KB FreeRTOS heap).
- No Wi-Fi or Bluetooth. Their ESP-IDF drivers rely on precompiled Espressif libraries, so they
  cannot be fully ported by hand from source.
- Use `pvPortMalloc()`, not `malloc()`. Task stack sizes are in words (4 bytes).
