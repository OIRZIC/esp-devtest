/* Every board provides this header with the same names: bsp/bsp_<board>/. */
#ifndef BSP_BOARD_H
#define BSP_BOARD_H

#include <stdbool.h>

#include "status.h"

#define BSP_LED_GPIO        2U      /* active high; many ESP32 DevKit boards */
#define BSP_BUTTON_GPIO     0U      /* BOOT button: low when pressed */
#define BSP_CONSOLE_UART    0U
#define BSP_CONSOLE_BAUD    115200U

/* Sets up watchdogs, clock and the board's pins. Call first in main(). */
status_t bsp_board_init(void);

void bsp_led_set(bool on);
bool bsp_button_get(void);          /* true while pressed; not debounced */

#endif
