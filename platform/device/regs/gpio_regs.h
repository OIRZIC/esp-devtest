/* GPIO matrix and IO_MUX registers */
#ifndef GPIO_REGS_H
#define GPIO_REGS_H

#include "regs/reg.h"

#define ESP32_GPIO_COUNT        40U

/* GPIO matrix. The "1" registers hold GPIO32-39. */
#define GPIO_OUT_W1TS           ESP32_REG(0x3FF44008U)
#define GPIO_OUT_W1TC           ESP32_REG(0x3FF4400CU)
#define GPIO_OUT1_W1TS          ESP32_REG(0x3FF44014U)
#define GPIO_OUT1_W1TC          ESP32_REG(0x3FF44018U)
#define GPIO_ENABLE_W1TS        ESP32_REG(0x3FF44024U)
#define GPIO_ENABLE_W1TC        ESP32_REG(0x3FF44028U)
#define GPIO_ENABLE1_W1TS       ESP32_REG(0x3FF44030U)
#define GPIO_ENABLE1_W1TC       ESP32_REG(0x3FF44034U)
#define GPIO_IN                 ESP32_REG(0x3FF4403CU)
#define GPIO_IN1                ESP32_REG(0x3FF44040U)
#define GPIO_FUNC_OUT_SEL(pin)  ESP32_REG(0x3FF44530U + 4U * (pin))
#define GPIO_FUNC_OUT_SIMPLE    256U    /* driven by GPIO_OUT, not a peripheral */

/* IO_MUX pad configuration */
#define IO_MUX_REG(offset)      ESP32_REG(0x3FF49000U + (offset))
#define IO_MUX_FUNC(n)          ((uint32_t)(n) << 12)
#define IO_MUX_DRIVE(n)         ((uint32_t)(n) << 10)
#define IO_MUX_INPUT_ENABLE     (1U << 9)
#define IO_MUX_FUNC_GPIO        2U

#endif
