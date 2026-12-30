/* Interrupt matrix registers */
#ifndef INTR_REGS_H
#define INTR_REGS_H

#include "regs/reg.h"

/* Interrupt matrix of core 0: which CPU interrupt each peripheral source raises */
#define DPORT_PRO_INTR_MAP(source)  ESP32_REG(0x3FF00104U + 4U * (source))
#define INTR_SOURCE_COUNT       69U
#define INTR_SOURCE_TIMER(n)    (14U + ((n) / 2U) * 4U + ((n) % 2U))
#define INTR_SOURCE_GPIO        22U
#define INTR_SOURCE_UART(n)     (34U + (n))

#endif
