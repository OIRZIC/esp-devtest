/* Watchdog registers */
#ifndef WDT_REGS_H
#define WDT_REGS_H

#include "regs/reg.h"

#define RTC_CNTL_WDTCONFIG0     ESP32_REG(0x3FF4808CU)
#define RTC_CNTL_WDTWPROTECT    ESP32_REG(0x3FF480A4U)
#define TIMG0_WDTCONFIG0        ESP32_REG(0x3FF5F048U)
#define TIMG0_WDTWPROTECT       ESP32_REG(0x3FF5F064U)
#define WDT_UNLOCK_KEY          0x50D83AA1U

#endif
