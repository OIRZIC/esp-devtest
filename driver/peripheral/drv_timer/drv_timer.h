/* The four 64-bit hardware timers, counting microseconds. */
#ifndef DRV_TIMER_H
#define DRV_TIMER_H

#include <stdint.h>

#include "status.h"

typedef void (*drv_timer_callback_t)(void *arg);

typedef struct {
    uint32_t period_us;             /* 0: count freely, without interrupts */
    drv_timer_callback_t callback;  /* runs in the interrupt, every period */
    void *arg;
} drv_timer_config_t;

/* Sets up timer 0-3, stopped at zero. Call drv_clock_init() first. */
status_t drv_timer_init(uint32_t timer, const drv_timer_config_t *config);

/* The timer must have been set up by drv_timer_init(). Not for use in interrupts. */
void drv_timer_start(uint32_t timer);
void drv_timer_stop(uint32_t timer);

/* Current count. Periodic timers restart from zero every period. Not for use in interrupts. */
uint64_t drv_timer_get_us(uint32_t timer);

#endif
