#include "mw_console.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

#include "drv_uart.h"

#define LINE_SIZE 160

static SemaphoreHandle_t s_mutex;
static uint32_t s_uart;

status_t mw_console_init(const mw_console_config_t *config)
{
    if (config == NULL) {
        return STATUS_INVALID_ARG;
    }
    if (s_mutex != NULL) {
        return STATUS_INVALID_STATE;
    }

    const drv_uart_config_t uart_config = { .baud = config->baud };
    const status_t status = drv_uart_init(config->uart, &uart_config);
    if (status != STATUS_OK) {
        return status;
    }
    s_uart = config->uart;
    s_mutex = xSemaphoreCreateMutex();
    return (s_mutex != NULL) ? STATUS_OK : STATUS_NO_MEMORY;
}

/* Terminals expect CR LF. */
static void write_text(const char *text)
{
    const char *newline;

    while ((newline = strchr(text, '\n')) != NULL) {
        drv_uart_write(s_uart, text, (size_t)(newline - text));
        drv_uart_write(s_uart, "\r\n", 2);
        text = newline + 1;
    }
    drv_uart_write(s_uart, text, strlen(text));
}

void mw_console_printf(const char *fmt, ...)
{
    char line[LINE_SIZE];
    va_list args;

    configASSERT(s_mutex != NULL);

    va_start(args, fmt);
    vsniprintf(line, sizeof(line), fmt, args);  /* newlib: integers only, much smaller */
    va_end(args);

    const bool lock = xTaskGetSchedulerState() == taskSCHEDULER_RUNNING;
    if (lock) {
        xSemaphoreTake(s_mutex, portMAX_DELAY);
    }
    write_text(line);
    if (lock) {
        xSemaphoreGive(s_mutex);
    }
}
