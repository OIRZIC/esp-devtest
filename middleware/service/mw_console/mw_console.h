#ifndef MW_CONSOLE_H
#define MW_CONSOLE_H

#include <stdint.h>

#include "status.h"

typedef struct {
    uint32_t uart;
    uint32_t baud;
} mw_console_config_t;

/* Call once, after bsp_board_init(). */
status_t mw_console_init(const mw_console_config_t *config);

/*
 * printf without floating point, up to 159 characters per call. Output of
 * different tasks is never mixed within a call. Not for use in interrupts.
 */
void mw_console_printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif
