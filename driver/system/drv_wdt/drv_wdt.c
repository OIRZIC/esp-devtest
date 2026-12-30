#include "drv_wdt.h"

#include "regs/wdt_regs.h"

void drv_wdt_stop(void)
{
    RTC_CNTL_WDTWPROTECT = WDT_UNLOCK_KEY;
    RTC_CNTL_WDTCONFIG0 = 0;
    RTC_CNTL_WDTWPROTECT = 0;

    TIMG0_WDTWPROTECT = WDT_UNLOCK_KEY;
    TIMG0_WDTCONFIG0 = 0;
    TIMG0_WDTWPROTECT = 0;
}
