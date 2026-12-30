#ifndef DRV_UART_H
#define DRV_UART_H

#include <stddef.h>
#include <stdint.h>

#include "FreeRTOS.h"

#include "status.h"

typedef struct {
    uint32_t baud;
    size_t rx_buffer_size;  /* bytes, allocated from the FreeRTOS heap; 0: transmit only */
} drv_uart_config_t;

/*
 * 8N1. Transmits by polling and receives by interrupt. Only UART0 is supported for now, on the
 * pins that the ROM has already set up (TX GPIO1, RX GPIO3); others return STATUS_NOT_SUPPORTED.
 * Call drv_clock_init() first: the baud rate depends on the APB clock.
 *
 * May be called again to change the baud rate, or to add a receive buffer to a UART that only
 * transmits. An existing receive buffer is kept: asking for another one returns
 * STATUS_INVALID_STATE.
 */
status_t drv_uart_init(uint32_t uart, const drv_uart_config_t *config);

/* Waits for room in the TX FIFO. */
void drv_uart_write(uint32_t uart, const void *data, size_t size);

/*
 * Waits up to timeout ticks for data, then copies what has been received, at most size bytes.
 * Returns the number of bytes: 0 after a timeout or without a receive buffer.
 * Only one task at a time may read from a UART.
 */
size_t drv_uart_read(uint32_t uart, void *data, size_t size, TickType_t timeout);

/* Number of times that received data was lost because it was not read fast enough. */
uint32_t drv_uart_get_rx_overruns(uint32_t uart);

/* Waits until the TX FIFO is empty. */
void drv_uart_flush(uint32_t uart);

#endif
