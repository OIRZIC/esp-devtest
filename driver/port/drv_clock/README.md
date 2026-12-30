# drv_clock

Runs the CPU at 240 MHz and the APB bus at 80 MHz from the PLL.

- Demo: `app_drv_timer`

## Ported from ESP-IDF

- Version: v5.4 (Apache-2.0)
- Files: `components/esp_hw_support/port/esp32/rtc_clk.c`,
  `components/hal/esp32/include/hal/clk_tree_ll.h`
- Changes: only 240 MHz from a 40 MHz crystal; fixed delays instead of waiting for the RTC slow
  clock; `status_t` instead of `abort()`.
- Left out: 80 and 160 MHz, APLL, RTC clocks, 26 MHz crystals, switching back to the crystal.
