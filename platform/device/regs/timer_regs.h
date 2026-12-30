/* Timer group registers */
#ifndef TIMER_REGS_H
#define TIMER_REGS_H

#include "regs/reg.h"

#define ESP32_TIMER_COUNT       4U

/* Timers: n = 0..3, two in each timer group */
#define TIMG_BASE(n)            (0x3FF5F000U + ((n) / 2U) * 0x1000U)
#define TIMG_REG(n, offset)     ESP32_REG(TIMG_BASE(n) + ((n) % 2U) * 0x24U + (offset))
#define TIMG_CONFIG(n)          TIMG_REG(n, 0x00U)
#define TIMG_EN                 (1U << 31)
#define TIMG_INCREASE           (1U << 30)
#define TIMG_AUTORELOAD         (1U << 29)
#define TIMG_DIVIDER(d)         ((uint32_t)(d) << 13)
#define TIMG_LEVEL_INT_EN       (1U << 11)
#define TIMG_ALARM_EN           (1U << 10)
#define TIMG_LO(n)              TIMG_REG(n, 0x04U)
#define TIMG_HI(n)              TIMG_REG(n, 0x08U)
#define TIMG_UPDATE(n)          TIMG_REG(n, 0x0CU)
#define TIMG_UPDATE_BUSY        (1U << 31)
#define TIMG_ALARMLO(n)         TIMG_REG(n, 0x10U)
#define TIMG_ALARMHI(n)         TIMG_REG(n, 0x14U)
#define TIMG_LOADLO(n)          TIMG_REG(n, 0x18U)
#define TIMG_LOADHI(n)          TIMG_REG(n, 0x1CU)
#define TIMG_LOAD(n)            TIMG_REG(n, 0x20U)
#define TIMG_INT_ENA(n)         ESP32_REG(TIMG_BASE(n) + 0x98U)
#define TIMG_INT_CLR(n)         ESP32_REG(TIMG_BASE(n) + 0xA4U)
#define TIMG_INT_BIT(n)         (1U << ((n) % 2U))

#endif
