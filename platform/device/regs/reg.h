/*
 * Access to ESP32 registers. Each peripheral has its own header in this folder.
 * Addresses are from the Technical Reference Manual, and from ESP-IDF v5.4 for the analog parts
 * that the manual leaves out.
 */
#ifndef REG_H
#define REG_H

#include <stdint.h>

#define ESP32_REG(addr)         (*(volatile uint32_t *)(addr))

#endif
