/* Clock, PLL and core voltage registers */
#ifndef CLOCK_REGS_H
#define CLOCK_REGS_H

#include "regs/reg.h"

/* Clocks */
#define RTC_CNTL_CLK_CONF       ESP32_REG(0x3FF48070U)
#define RTC_CNTL_SOC_CLK_SEL    (3U << 27)      /* 0 = crystal */
#define SYSCON_SYSCLK_CONF      ESP32_REG(0x3FF66000U)
#define RTC_CNTL_SOC_CLK_PLL    (1U << 27)
#define SYSCON_PRE_DIV          0x3FFU          /* crystal divider minus one */
#define SYSCON_XTAL_TICK_CONF   ESP32_REG(0x3FF66004U)  /* REF_TICK divider minus one */
#define SYSCON_PLL_TICK_CONF    ESP32_REG(0x3FF66008U)
#define DPORT_CPU_PER_CONF      ESP32_REG(0x3FF0003CU)
#define DPORT_CPU_240MHZ        2U

/* PLL power, its internal I2C bus and the core voltage */
#define RTC_CNTL_OPTIONS0       ESP32_REG(0x3FF48000U)
#define RTC_CNTL_BIAS_I2C_FORCE_PD  (1U << 18)
#define RTC_CNTL_BBPLL_FORCE_PD     (1U << 10)
#define RTC_CNTL_BBPLL_I2C_FORCE_PD (1U << 8)
#define RTC_CNTL_BB_I2C_FORCE_PD    (1U << 6)
#define RTC_CNTL_VOLTAGE        ESP32_REG(0x3FF4807CU)  /* named RTC_CNTL_REG by Espressif */
#define RTC_CNTL_DIG_DBIAS_WAK(level)   ((uint32_t)(level) << 11)
#define ANA_CONFIG              ESP32_REG(0x6000E044U)
#define ANA_CONFIG_BBPLL_DISABLE    (1U << 17)
#define I2C_BBPLL_BLOCK         0x66U
#define I2C_BBPLL_HOST          4U
#define ROM_I2C_WRITE_REG       0x400041A4U     /* function in ROM */

#endif
