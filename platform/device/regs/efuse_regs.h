/* Factory settings in eFuse */
#ifndef EFUSE_REGS_H
#define EFUSE_REGS_H

#include "regs/reg.h"

#define EFUSE_BLK0_RDATA3       ESP32_REG(0x3FF5A00CU)
#define EFUSE_CPU_FREQ_LOW      (1U << 12)      /* with RATED: 160 MHz at most */
#define EFUSE_CPU_FREQ_RATED    (1U << 13)
#define EFUSE_BLK0_RDATA5       ESP32_REG(0x3FF5A014U)
#define EFUSE_VOL_LEVEL_HP_INV(r)   (((r) >> 22) & 3U)

#endif
