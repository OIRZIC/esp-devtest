#include "drv_intr.h"

#include <stddef.h>

#include "FreeRTOS.h"
#include "task.h"
#include "xtensa_api.h"

#include "regs/intr_regs.h"

#define LINE_COUNT  (sizeof(s_lines) / sizeof(s_lines[0]))

/* CPU interrupts that are external, level-triggered and level 1: see core-isa.h. */
static const uint8_t s_lines[] = { 0, 1, 2, 3, 4, 5, 8, 9, 12, 13, 17, 18 };
static uint8_t s_sources[LINE_COUNT];   /* source on each line */
static size_t s_used;

status_t drv_intr_set_handler(uint32_t source, drv_intr_handler_t handler, void *arg)
{
    if (source >= INTR_SOURCE_COUNT || handler == NULL) {
        return STATUS_INVALID_ARG;
    }

    status_t status = STATUS_NO_MEMORY;
    taskENTER_CRITICAL();
    size_t i = 0;
    while (i < s_used && s_sources[i] != source) {
        i++;
    }
    if (i < LINE_COUNT) {
        if (i == s_used) {
            s_sources[i] = (uint8_t)source;
            s_used++;
        }
        xt_set_interrupt_handler(s_lines[i], handler, arg);
        DPORT_PRO_INTR_MAP(source) = s_lines[i];
        xt_interrupt_enable(s_lines[i]);
        status = STATUS_OK;
    }
    taskEXIT_CRITICAL();
    return status;
}
