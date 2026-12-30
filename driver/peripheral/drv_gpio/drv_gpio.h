#ifndef DRV_GPIO_H
#define DRV_GPIO_H

#include <stdbool.h>
#include <stdint.h>

#include "status.h"

typedef enum {
    DRV_GPIO_INPUT,
    DRV_GPIO_OUTPUT,    /* push-pull; drv_gpio_read() returns the level on the pin */
} drv_gpio_direction_t;

typedef struct {
    drv_gpio_direction_t direction;
    bool initial_level;     /* outputs only */
} drv_gpio_config_t;

/*
 * Returns STATUS_INVALID_ARG for pins that do not exist, GPIO6-11 (SPI flash) and
 * outputs on GPIO34-39 (input only). Internal pull resistors are not configured.
 */
status_t drv_gpio_init(uint32_t pin, const drv_gpio_config_t *config);

/* The pin must have been set up by drv_gpio_init(). */
void drv_gpio_write(uint32_t pin, bool level);
bool drv_gpio_read(uint32_t pin);

#endif
