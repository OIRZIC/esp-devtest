/*
 * The PLL sequence and its settings follow ESP-IDF v5.4:
 *   components/esp_hw_support/port/esp32/rtc_clk.c
 *   components/hal/esp32/include/hal/clk_tree_ll.h
 * SPDX-FileCopyrightText: 2015-2024 Espressif Systems (Shanghai) CO LTD
 * SPDX-License-Identifier: Apache-2.0
 */
#include "drv_clock.h"

#include "FreeRTOSConfig.h"
#include "regs/clock_regs.h"
#include "regs/efuse_regs.h"

#define CRYSTAL_MHZ     40U
#define CPU_MHZ         240U
#define APB_MHZ         80U

_Static_assert(configCPU_CLOCK_HZ == CPU_MHZ * 1000000U,
               "configCPU_CLOCK_HZ must match the CPU clock set in drv_clock_init()");

/* The PLL's registers sit on an internal I2C bus that only the ROM code documents. */
static void pll_write(uint8_t reg, uint8_t value)
{
    typedef void (*rom_i2c_write_t)(uint8_t block, uint8_t host, uint8_t reg, uint8_t value);
    ((rom_i2c_write_t)ROM_I2C_WRITE_REG)(I2C_BBPLL_BLOCK, I2C_BBPLL_HOST, reg, value);
}

/* The CPU must be running from the crystal. */
static void delay_us(uint32_t us)
{
    const uint32_t start = drv_clock_get_cycles();
    while (drv_clock_get_cycles() - start < us * CRYSTAL_MHZ) {
    }
}

static void switch_to_crystal(void)
{
    SYSCON_SYSCLK_CONF &= ~SYSCON_PRE_DIV;
    SYSCON_XTAL_TICK_CONF = CRYSTAL_MHZ - 1U;
    RTC_CNTL_CLK_CONF &= ~RTC_CNTL_SOC_CLK_SEL;
}

/* 240 MHz needs a higher core voltage, calibrated per chip in the factory. */
static void raise_core_voltage(void)
{
    const uint32_t level = 7U - EFUSE_VOL_LEVEL_HP_INV(EFUSE_BLK0_RDATA5);
    RTC_CNTL_VOLTAGE = (RTC_CNTL_VOLTAGE & ~RTC_CNTL_DIG_DBIAS_WAK(7U))
                       | RTC_CNTL_DIG_DBIAS_WAK(level);
    delay_us(3);
}

static void start_pll_480mhz(void)
{
    ANA_CONFIG &= ~ANA_CONFIG_BBPLL_DISABLE;
    RTC_CNTL_OPTIONS0 &= ~(RTC_CNTL_BIAS_I2C_FORCE_PD | RTC_CNTL_BBPLL_FORCE_PD
                           | RTC_CNTL_BBPLL_I2C_FORCE_PD | RTC_CNTL_BB_I2C_FORCE_PD);
    /* Back to reset values */
    pll_write(0, 0x18);
    pll_write(1, 0x20);
    pll_write(4, 0x9A);
    pll_write(10, 0x00);
    pll_write(12, 0x00);
    delay_us(20);               /* at least one cycle of the 150 kHz RTC clock */

    raise_core_voltage();

    /* 480 MHz from a 40 MHz crystal */
    pll_write(11, 0xC3);
    pll_write(9, 0x74);
    pll_write(2, 0x00);         /* reference divider */
    pll_write(3, 28);           /* feedback divider */
    pll_write(5, (3U << 6) | 6U);   /* bandwidth, charge pump current */
    delay_us(160);              /* lock time */
}

status_t drv_clock_init(void)
{
    const uint32_t rating = EFUSE_CPU_FREQ_RATED | EFUSE_CPU_FREQ_LOW;
    if ((EFUSE_BLK0_RDATA3 & rating) == rating) {
        return STATUS_NOT_SUPPORTED;
    }

    switch_to_crystal();
    start_pll_480mhz();

    DPORT_CPU_PER_CONF = DPORT_CPU_240MHZ;
    SYSCON_PLL_TICK_CONF = APB_MHZ - 1U;
    RTC_CNTL_CLK_CONF = (RTC_CNTL_CLK_CONF & ~RTC_CNTL_SOC_CLK_SEL) | RTC_CNTL_SOC_CLK_PLL;
    return STATUS_OK;
}

uint32_t drv_clock_get_apb_hz(void)
{
    return APB_MHZ * 1000000U;
}

uint32_t drv_clock_get_cycles(void)
{
    uint32_t cycles;
    __asm__ volatile ("rsr.ccount %0" : "=a" (cycles));
    return cycles;
}
