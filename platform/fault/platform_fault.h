#ifndef PLATFORM_FAULT_H
#define PLATFORM_FAULT_H

/* Reports CPU exceptions on UART0, then halts. Called by the startup code. */
void platform_fault_install(void);

#endif
