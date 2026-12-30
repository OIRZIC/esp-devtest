#ifndef DRV_WDT_H
#define DRV_WDT_H

/* Stops the two watchdogs that the ROM leaves running when it boots from flash. */
void drv_wdt_stop(void);

#endif
