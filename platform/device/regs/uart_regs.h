/* UART registers */
#ifndef UART_REGS_H
#define UART_REGS_H

#include "regs/reg.h"

#define ESP32_UART_COUNT        3U

/* UART: n = 0..2 */
#define UART_BASE(n)            ((n) == 0U ? 0x3FF40000U : (n) == 1U ? 0x3FF50000U : 0x3FF6E000U)
#define UART_FIFO(n)            ESP32_REG(UART_BASE(n) + 0x00U)
#define UART_INT_ST(n)          ESP32_REG(UART_BASE(n) + 0x08U)     /* enabled and pending */
#define UART_INT_ENA(n)         ESP32_REG(UART_BASE(n) + 0x0CU)
#define UART_INT_CLR(n)         ESP32_REG(UART_BASE(n) + 0x10U)
#define UART_INT_RXFIFO_FULL    (1U << 0)       /* reached the CONF1 threshold */
#define UART_INT_RXFIFO_OVF     (1U << 4)       /* bytes were lost */
#define UART_INT_RXFIFO_TOUT    (1U << 8)       /* line went quiet with bytes in the FIFO */
#define UART_CLKDIV(n)          ESP32_REG(UART_BASE(n) + 0x14U)
#define UART_STATUS(n)          ESP32_REG(UART_BASE(n) + 0x1CU)
#define UART_STATUS_RXFIFO(s)   ((s) & 0xFFU)
#define UART_STATUS_TXFIFO(s)   (((s) >> 16) & 0xFFU)
#define UART_CONF0(n)           ESP32_REG(UART_BASE(n) + 0x20U)
#define UART_CONF0_CLOCK_APB    (1U << 27)
#define UART_CONF1(n)           ESP32_REG(UART_BASE(n) + 0x24U)
#define UART_CONF1_RXFIFO_FULL(bytes)   ((uint32_t)(bytes) & 0x7FU)
#define UART_CONF1_RXFIFO_FULL_MASK     0x7FU
#define UART_CONF1_RX_TOUT(bits)        ((1U << 31) | (((uint32_t)(bits) / 8U) << 24))
#define UART_CONF1_RX_TOUT_MASK         (0xFFU << 24)
#define UART_MEM_RX_STATUS(n)   ESP32_REG(UART_BASE(n) + 0x60U)
#define UART_MEM_RX_READ(s)     (((s) >> 2) & 0x7FFU)
#define UART_MEM_RX_WRITE(s)    (((s) >> 13) & 0x7FFU)

#endif
