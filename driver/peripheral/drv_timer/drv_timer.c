#include "drv_timer.h"

#include <stddef.h>

#include "FreeRTOS.h"
#include "task.h"

#include "drv_clock.h"
#include "drv_intr.h"
#include "regs/intr_regs.h"
#include "regs/timer_regs.h"

typedef struct {
    drv_timer_callback_t callback;
    void *arg;
} timer_state_t;

static timer_state_t s_timers[ESP32_TIMER_COUNT];

static void timer_isr(void *arg)
{
    const uint32_t timer = (uint32_t)arg;

    TIMG_INT_CLR(timer) = TIMG_INT_BIT(timer);
    TIMG_CONFIG(timer) |= TIMG_ALARM_EN;    /* the hardware clears it on every alarm */
    s_timers[timer].callback(s_timers[timer].arg);
}

status_t drv_timer_init(uint32_t timer, const drv_timer_config_t *config)
{
    if (timer >= ESP32_TIMER_COUNT || config == NULL
        || (config->period_us != 0U && config->callback == NULL)) {
        return STATUS_INVALID_ARG;
    }

    uint32_t settings = TIMG_INCREASE | TIMG_DIVIDER(drv_clock_get_apb_hz() / 1000000U);
    if (config->period_us != 0U) {
        settings |= TIMG_AUTORELOAD | TIMG_LEVEL_INT_EN | TIMG_ALARM_EN;
    }

    taskENTER_CRITICAL();
    TIMG_INT_ENA(timer) &= ~TIMG_INT_BIT(timer);
    TIMG_CONFIG(timer) = 0;
    TIMG_INT_CLR(timer) = TIMG_INT_BIT(timer);
    s_timers[timer].callback = config->callback;
    s_timers[timer].arg = config->arg;
    TIMG_CONFIG(timer) = settings;
    TIMG_LOADLO(timer) = 0;
    TIMG_LOADHI(timer) = 0;
    TIMG_LOAD(timer) = 1;
    TIMG_ALARMLO(timer) = config->period_us;
    TIMG_ALARMHI(timer) = 0;
    taskEXIT_CRITICAL();

    if (config->period_us == 0U) {
        return STATUS_OK;
    }
    const status_t status = drv_intr_set_handler(INTR_SOURCE_TIMER(timer), timer_isr,
                                                 (void *)timer);
    if (status == STATUS_OK) {
        taskENTER_CRITICAL();
        TIMG_INT_ENA(timer) |= TIMG_INT_BIT(timer);
        taskEXIT_CRITICAL();
    }
    return status;
}

void drv_timer_start(uint32_t timer)
{
    taskENTER_CRITICAL();
    TIMG_CONFIG(timer) |= TIMG_EN;
    taskEXIT_CRITICAL();
}

void drv_timer_stop(uint32_t timer)
{
    taskENTER_CRITICAL();
    TIMG_CONFIG(timer) &= ~TIMG_EN;
    taskEXIT_CRITICAL();
}

uint64_t drv_timer_get_us(uint32_t timer)
{
    taskENTER_CRITICAL();
    /* Copies the running counter to the LO and HI registers. */
    TIMG_UPDATE(timer) = TIMG_UPDATE_BUSY;
    while ((TIMG_UPDATE(timer) & TIMG_UPDATE_BUSY) != 0U) {
    }
    const uint32_t low = TIMG_LO(timer);
    const uint32_t high = TIMG_HI(timer);
    taskEXIT_CRITICAL();
    return ((uint64_t)high << 32) | low;
}
