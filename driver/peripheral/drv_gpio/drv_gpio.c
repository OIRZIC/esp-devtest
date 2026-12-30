#include "drv_gpio.h"

#include <stddef.h>

#include "regs/gpio_regs.h"

#define FIRST_INPUT_ONLY_PIN 34U

/* IO_MUX register offset of each usable pin; 0 = not usable. */
static const uint8_t s_mux_offset[ESP32_GPIO_COUNT] = {
    [0] = 0x44,  [1] = 0x88,  [2] = 0x40,  [3] = 0x84,  [4] = 0x48,  [5] = 0x6C,
    [12] = 0x34, [13] = 0x38, [14] = 0x30, [15] = 0x3C, [16] = 0x4C, [17] = 0x50,
    [18] = 0x70, [19] = 0x74, [21] = 0x7C, [22] = 0x80, [23] = 0x8C, [25] = 0x24,
    [26] = 0x28, [27] = 0x2C, [32] = 0x1C, [33] = 0x20, [34] = 0x14, [35] = 0x18,
    [36] = 0x04, [37] = 0x08, [38] = 0x0C, [39] = 0x10,
};

static void output_enable(uint32_t pin, bool enable)
{
    if (pin < 32U) {
        if (enable) {
            GPIO_ENABLE_W1TS = 1U << pin;
        } else {
            GPIO_ENABLE_W1TC = 1U << pin;
        }
    } else if (enable) {
        GPIO_ENABLE1_W1TS = 1U << (pin - 32U);
    } else {
        GPIO_ENABLE1_W1TC = 1U << (pin - 32U);
    }
}

status_t drv_gpio_init(uint32_t pin, const drv_gpio_config_t *config)
{
    if (config == NULL || pin >= ESP32_GPIO_COUNT || s_mux_offset[pin] == 0U) {
        return STATUS_INVALID_ARG;
    }
    const bool output = config->direction == DRV_GPIO_OUTPUT;
    if (output && pin >= FIRST_INPUT_ONLY_PIN) {
        return STATUS_INVALID_ARG;
    }

    output_enable(pin, false);
    IO_MUX_REG(s_mux_offset[pin]) = IO_MUX_FUNC(IO_MUX_FUNC_GPIO) | IO_MUX_DRIVE(2U)
                                    | IO_MUX_INPUT_ENABLE;
    if (output) {
        drv_gpio_write(pin, config->initial_level);
        GPIO_FUNC_OUT_SEL(pin) = GPIO_FUNC_OUT_SIMPLE;
        output_enable(pin, true);
    }
    return STATUS_OK;
}

void drv_gpio_write(uint32_t pin, bool level)
{
    if (pin < 32U) {
        if (level) {
            GPIO_OUT_W1TS = 1U << pin;
        } else {
            GPIO_OUT_W1TC = 1U << pin;
        }
    } else if (level) {
        GPIO_OUT1_W1TS = 1U << (pin - 32U);
    } else {
        GPIO_OUT1_W1TC = 1U << (pin - 32U);
    }
}

bool drv_gpio_read(uint32_t pin)
{
    if (pin < 32U) {
        return ((GPIO_IN >> pin) & 1U) != 0U;
    }
    return ((GPIO_IN1 >> (pin - 32U)) & 1U) != 0U;
}
