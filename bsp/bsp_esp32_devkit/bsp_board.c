#include "bsp_board.h"

#include "drv_clock.h"
#include "drv_gpio.h"
#include "drv_uart.h"
#include "drv_wdt.h"

status_t bsp_board_init(void)
{
    drv_wdt_stop();
    drv_uart_flush(BSP_CONSOLE_UART);   /* let the ROM's output finish at its own baud */
    status_t status = drv_clock_init();
    if (status != STATUS_OK) {
        return status;
    }

    const drv_gpio_config_t led = { .direction = DRV_GPIO_OUTPUT, .initial_level = false };
    status = drv_gpio_init(BSP_LED_GPIO, &led);
    if (status != STATUS_OK) {
        return status;
    }
    const drv_gpio_config_t button = { .direction = DRV_GPIO_INPUT };
    return drv_gpio_init(BSP_BUTTON_GPIO, &button);
}

void bsp_led_set(bool on)
{
    drv_gpio_write(BSP_LED_GPIO, on);
}

bool bsp_button_get(void)
{
    return !drv_gpio_read(BSP_BUTTON_GPIO);
}
