#include "drv_uart.h"

#include "FreeRTOS.h"
#include "stream_buffer.h"

#include "drv_clock.h"
#include "drv_intr.h"
#include "regs/intr_regs.h"
#include "regs/uart_regs.h"

#define TX_FIFO_LIMIT       126U
#define RX_FIFO_SIZE        128U
#define RX_FULL_THRESHOLD   64U     /* leaves half of the FIFO for the interrupt latency */
#define RX_TIMEOUT_BITS     24U     /* a bit over two characters */
#define RX_INTERRUPTS       (UART_INT_RXFIFO_FULL | UART_INT_RXFIFO_TOUT | UART_INT_RXFIFO_OVF)

typedef struct {
    StreamBufferHandle_t buffer;    /* NULL: transmit only */
    volatile uint32_t overruns;
} uart_rx_t;

static uart_rx_t s_rx[ESP32_UART_COUNT];

/* The byte count in UART_STATUS is unreliable while the FIFO is read over the APB bus, so
 * compare the FIFO pointers instead, as ESP-IDF does (uart_ll_get_rxfifo_len). */
static uint32_t rx_fifo_count(uint32_t uart)
{
    const uint32_t count = UART_STATUS_RXFIFO(UART_STATUS(uart));
    const uint32_t pointers = UART_MEM_RX_STATUS(uart);
    const uint32_t read = UART_MEM_RX_READ(pointers);
    const uint32_t write = UART_MEM_RX_WRITE(pointers);

    if (read == write) {
        return (count > 0U) ? RX_FIFO_SIZE : 0U;
    }
    return (write > read) ? write - read : write + RX_FIFO_SIZE - read;
}

static void rx_isr(void *arg)
{
    const uint32_t uart = (uint32_t)arg;
    uart_rx_t *rx = &s_rx[uart];
    const uint32_t pending = UART_INT_ST(uart);
    BaseType_t woken = pdFALSE;
    uint8_t data[RX_FIFO_SIZE];

    const uint32_t count = rx_fifo_count(uart);
    for (uint32_t i = 0; i < count; i++) {
        data[i] = (uint8_t)UART_FIFO(uart);
    }
    /* Only after reading: the causes stay active while the FIFO holds data. */
    UART_INT_CLR(uart) = pending;

    const size_t stored = xStreamBufferSendFromISR(rx->buffer, data, count, &woken);
    if (stored < count || (pending & UART_INT_RXFIFO_OVF) != 0U) {
        rx->overruns++;
    }
    portYIELD_FROM_ISR(woken);
}

static status_t start_rx(uint32_t uart, size_t buffer_size)
{
    StreamBufferHandle_t buffer = xStreamBufferCreate(buffer_size, 1);
    if (buffer == NULL) {
        return STATUS_NO_MEMORY;
    }
    s_rx[uart].buffer = buffer;

    UART_CONF1(uart) = (UART_CONF1(uart) & ~(UART_CONF1_RXFIFO_FULL_MASK | UART_CONF1_RX_TOUT_MASK))
                       | UART_CONF1_RXFIFO_FULL(RX_FULL_THRESHOLD)
                       | UART_CONF1_RX_TOUT(RX_TIMEOUT_BITS);
    /* Discard what arrived before, possibly at another baud rate. */
    while (rx_fifo_count(uart) > 0U) {
        (void)UART_FIFO(uart);
    }
    UART_INT_CLR(uart) = RX_INTERRUPTS;

    const status_t status = drv_intr_set_handler(INTR_SOURCE_UART(uart), rx_isr, (void *)uart);
    if (status != STATUS_OK) {
        s_rx[uart].buffer = NULL;
        vStreamBufferDelete(buffer);
        return status;
    }
    UART_INT_ENA(uart) = RX_INTERRUPTS;
    return STATUS_OK;
}

status_t drv_uart_init(uint32_t uart, const drv_uart_config_t *config)
{
    if (uart >= ESP32_UART_COUNT || config == NULL || config->baud == 0U) {
        return STATUS_INVALID_ARG;
    }
    if (uart != 0U) {
        return STATUS_NOT_SUPPORTED;
    }
    if (config->rx_buffer_size != 0U && s_rx[uart].buffer != NULL) {
        return STATUS_INVALID_STATE;
    }

    /* Divider in 1/16 steps: integer part in bits 0-19, fraction in 20-23. */
    const uint32_t div = (drv_clock_get_apb_hz() * 16U + config->baud / 2U) / config->baud;
    if ((div >> 4) == 0U || (div >> 4) > 0xFFFFFU) {
        return STATUS_INVALID_ARG;
    }
    if (s_rx[uart].buffer == NULL) {
        UART_INT_ENA(uart) = 0;     /* the ROM may have left some enabled */
    }
    drv_uart_flush(uart);
    UART_CONF0(uart) |= UART_CONF0_CLOCK_APB;
    UART_CLKDIV(uart) = (div >> 4) | ((div & 0xFU) << 20);

    return (config->rx_buffer_size != 0U) ? start_rx(uart, config->rx_buffer_size) : STATUS_OK;
}

void drv_uart_write(uint32_t uart, const void *data, size_t size)
{
    const uint8_t *bytes = data;

    for (size_t i = 0; i < size; i++) {
        while (UART_STATUS_TXFIFO(UART_STATUS(uart)) >= TX_FIFO_LIMIT) {
        }
        UART_FIFO(uart) = bytes[i];
    }
}

size_t drv_uart_read(uint32_t uart, void *data, size_t size, TickType_t timeout)
{
    if (s_rx[uart].buffer == NULL) {
        return 0;
    }
    return xStreamBufferReceive(s_rx[uart].buffer, data, size, timeout);
}

uint32_t drv_uart_get_rx_overruns(uint32_t uart)
{
    return s_rx[uart].overruns;
}

void drv_uart_flush(uint32_t uart)
{
    while (UART_STATUS_TXFIFO(UART_STATUS(uart)) != 0U) {
    }
}
