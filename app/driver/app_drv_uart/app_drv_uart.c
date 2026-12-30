/*
 * drv_uart demo: echoes what is typed on the console UART. The task sleeps until the receive
 * interrupt delivers data, and reports when data was lost.
 */
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "drv_uart.h"

#define TASK_STACK      1024    /* words */
#define RX_BUFFER_SIZE  1024U   /* bytes: 89 ms of data at 115200 baud */

static void echo_task(void *arg)
{
    (void)arg;
    static const char prompt[] = "\r\napp_drv_uart: type something\r\n";
    static const char lost[] = "\r\n*** data lost\r\n";
    uint8_t data[64];
    uint32_t overruns = 0;

    drv_uart_write(BSP_CONSOLE_UART, prompt, sizeof(prompt) - 1U);
    for (;;) {
        const size_t count = drv_uart_read(BSP_CONSOLE_UART, data, sizeof(data), portMAX_DELAY);
        drv_uart_write(BSP_CONSOLE_UART, data, count);

        const uint32_t now = drv_uart_get_rx_overruns(BSP_CONSOLE_UART);
        if (now != overruns) {
            overruns = now;
            drv_uart_write(BSP_CONSOLE_UART, lost, sizeof(lost) - 1U);
        }
    }
}

int main(void)
{
    const drv_uart_config_t uart = { .baud = BSP_CONSOLE_BAUD, .rx_buffer_size = RX_BUFFER_SIZE };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = drv_uart_init(BSP_CONSOLE_UART, &uart);
    configASSERT(status == STATUS_OK);

    const BaseType_t ok = xTaskCreate(echo_task, "echo", TASK_STACK, NULL, 2, NULL);
    configASSERT(ok == pdPASS);
    vTaskStartScheduler();
    configASSERT(0);
    return 0;
}
