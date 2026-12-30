/*
 * mw_console demo: three tasks of equal priority print long lines at the same time.
 * Each line must come out whole, never mixed with another task's.
 */
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "mw_console.h"

#define TASK_STACK  1024    /* words */
#define PERIOD      pdMS_TO_TICKS(200)

static void print_task(void *arg)
{
    const char id = (char)(uintptr_t)arg;
    char text[41];

    for (unsigned i = 0; i < sizeof(text) - 1U; i++) {
        text[i] = id;
    }
    text[sizeof(text) - 1U] = '\0';

    for (unsigned count = 0;; count++) {
        mw_console_printf("<%c %5u 0x%04x %s>\n", id, count, count, text);
        vTaskDelay(PERIOD);
    }
}

int main(void)
{
    const mw_console_config_t console = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = mw_console_init(&console);
    configASSERT(status == STATUS_OK);
    mw_console_printf("\napp_mw_console\n");

    for (uintptr_t id = 'A'; id <= 'C'; id++) {
        const BaseType_t ok = xTaskCreate(print_task, "print", TASK_STACK, (void *)id, 2, NULL);
        configASSERT(ok == pdPASS);
    }
    vTaskStartScheduler();
    configASSERT(0);
    return 0;
}
