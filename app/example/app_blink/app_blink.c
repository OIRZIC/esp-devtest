/*
 * Two tasks and a queue: a producer task sends a counter through a queue, and a consumer
 * task toggles the LED and prints what it received.
 */
#include <stdint.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "bsp_board.h"
#include "mw_console.h"

#define QUEUE_LENGTH    8
#define PRODUCE_PERIOD  pdMS_TO_TICKS(500)
#define TASK_STACK      1024    /* words (4096 bytes) */

static QueueHandle_t s_queue;

static void producer_task(void *arg)
{
    (void)arg;
    uint32_t counter = 0;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        if (xQueueSend(s_queue, &counter, 0) != pdPASS) {
            mw_console_printf("queue full, dropped %lu\n", (unsigned long)counter);
        }
        counter++;
        vTaskDelayUntil(&last_wake, PRODUCE_PERIOD);
    }
}

static void consumer_task(void *arg)
{
    (void)arg;
    uint32_t value;

    for (;;) {
        if (xQueueReceive(s_queue, &value, portMAX_DELAY) == pdPASS) {
            bsp_led_set((value & 1U) != 0U);
            mw_console_printf("[%lu ms] received %lu, min free stack %lu words\n",
                              (unsigned long)(xTaskGetTickCount() * portTICK_PERIOD_MS),
                              (unsigned long)value,
                              (unsigned long)uxTaskGetStackHighWaterMark(NULL));
        }
    }
}

int main(void)
{
    const mw_console_config_t console = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = mw_console_init(&console);
    configASSERT(status == STATUS_OK);
    mw_console_printf("\napp_blink: FreeRTOS %s\n", tskKERNEL_VERSION_NUMBER);

    s_queue = xQueueCreate(QUEUE_LENGTH, sizeof(uint32_t));
    configASSERT(s_queue != NULL);

    BaseType_t ok = xTaskCreate(consumer_task, "consumer", TASK_STACK, NULL, 3, NULL);
    configASSERT(ok == pdPASS);
    ok = xTaskCreate(producer_task, "producer", TASK_STACK, NULL, 2, NULL);
    configASSERT(ok == pdPASS);

    vTaskStartScheduler();
    configASSERT(0);    /* only reached if the scheduler could not start */
    return 0;
}
