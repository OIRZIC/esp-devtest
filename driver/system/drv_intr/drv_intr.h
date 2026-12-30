/* Connects peripheral interrupts to the CPU through the ESP32 interrupt matrix. For drivers. */
#ifndef DRV_INTR_H
#define DRV_INTR_H

#include <stdint.h>

#include "status.h"

typedef void (*drv_intr_handler_t)(void *arg);

/*
 * Installs and enables the handler of a peripheral interrupt: one of INTR_SOURCE_* in regs/intr_regs.h.
 * Calling it again for the same source replaces the handler.
 *
 * Handlers run at interrupt level 1 and may use the FreeRTOS ...FromISR functions. They must
 * clear the interrupt in the peripheral, or they are called again at once.
 * Returns STATUS_NO_MEMORY when all 12 CPU interrupts are taken. Not for use in interrupts.
 */
status_t drv_intr_set_handler(uint32_t source, drv_intr_handler_t handler, void *arg);

#endif
