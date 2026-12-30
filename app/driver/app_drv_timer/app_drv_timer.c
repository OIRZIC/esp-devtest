/*
 * drv_timer demo and clock check. A 1 ms timer interrupt wakes a task once a second, which
 * compares three clocks with the free-running timer: CPU cycles, FreeRTOS ticks and interrupts.
 * Expected on every line: about 1000000 us, 240000 kHz, 1000 ticks and 1000 interrupts.
 */
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "drv_clock.h"
#include "drv_timer.h"
#include "mw_console.h"

#define TASK_STACK          1024    /* words */
#define CLOCK_TIMER         0U
#define PERIODIC_TIMER      1U
#define PERIOD_US           1000U
#define PERIODS_PER_REPORT  1000U

static TaskHandle_t s_report_task;
static volatile uint32_t s_interrupts;

static void on_period(void *arg)
{
    (void)arg;
    BaseType_t woken = pdFALSE;

    s_interrupts++;
    if ((s_interrupts % PERIODS_PER_REPORT) == 0U) {
        vTaskNotifyGiveFromISR(s_report_task, &woken);
    }
    portYIELD_FROM_ISR(woken);
}

static void report_task(void *arg)
{
    (void)arg;
    drv_timer_start(CLOCK_TIMER);
    drv_timer_start(PERIODIC_TIMER);

    uint64_t last_us = drv_timer_get_us(CLOCK_TIMER);
    uint32_t last_cycles = drv_clock_get_cycles();
    TickType_t last_ticks = xTaskGetTickCount();
    uint32_t last_interrupts = s_interrupts;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        const uint64_t us = drv_timer_get_us(CLOCK_TIMER);
        const uint32_t cycles = drv_clock_get_cycles();
        const TickType_t ticks = xTaskGetTickCount();
        const uint32_t interrupts = s_interrupts;

        const uint32_t elapsed_us = (uint32_t)(us - last_us);
        const uint32_t khz = (uint32_t)((uint64_t)(cycles - last_cycles) * 1000U / elapsed_us);
        mw_console_printf("%lu us: cpu %lu kHz, %lu ticks, %lu interrupts\n",
                          (unsigned long)elapsed_us, (unsigned long)khz,
                          (unsigned long)(ticks - last_ticks),
                          (unsigned long)(interrupts - last_interrupts));
        last_us = us;
        last_cycles = cycles;
        last_ticks = ticks;
        last_interrupts = interrupts;
    }
}

int main(void)
{
    const mw_console_config_t console = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };
    const drv_timer_config_t clock = { .period_us = 0 };
    const drv_timer_config_t periodic = { .period_us = PERIOD_US, .callback = on_period };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = mw_console_init(&console);
    configASSERT(status == STATUS_OK);
    mw_console_printf("\napp_drv_timer\n");

    status = drv_timer_init(CLOCK_TIMER, &clock);
    configASSERT(status == STATUS_OK);
    status = drv_timer_init(PERIODIC_TIMER, &periodic);
    configASSERT(status == STATUS_OK);

    const BaseType_t ok = xTaskCreate(report_task, "report", TASK_STACK, NULL, 2, &s_report_task);
    configASSERT(ok == pdPASS);
    vTaskStartScheduler();
    configASSERT(0);
    return 0;
}
