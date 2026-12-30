#ifndef DRV_CLOCK_H
#define DRV_CLOCK_H

#include <stdint.h>

#include "status.h"

/*
 * Runs the CPU at 240 MHz and the APB bus at 80 MHz from the PLL. Needs a 40 MHz crystal.
 * Changes the APB clock, so peripherals must be initialised afterwards.
 * Returns STATUS_NOT_SUPPORTED on chips rated for 160 MHz only; the clock is then unchanged.
 */
status_t drv_clock_init(void);

/* Clock of UART, timers and most other peripherals. */
uint32_t drv_clock_get_apb_hz(void);

/* CPU cycle counter; wraps every 17.9 s at 240 MHz. */
uint32_t drv_clock_get_cycles(void);

#endif
