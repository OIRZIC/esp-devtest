/*
 * drv_gpio demo: checks that bad pins are rejected, then toggles the LED pin, reads
 * the level back from the pad and shows the BOOT button.
 */
#include "FreeRTOS.h"
#include "task.h"

#include "bsp_board.h"
#include "drv_gpio.h"
#include "mw_console.h"

#define TASK_STACK  1024    /* words */
#define PERIOD      pdMS_TO_TICKS(500)

static void check_rejected(uint32_t pin, drv_gpio_direction_t direction)
{
    const drv_gpio_config_t config = { .direction = direction };
    const bool rejected = drv_gpio_init(pin, &config) == STATUS_INVALID_ARG;

    mw_console_printf("GPIO%u as %s: %s\n", (unsigned)pin,
                      direction == DRV_GPIO_OUTPUT ? "output" : "input",
                      rejected ? "rejected, OK" : "accepted, FAIL");
}

static void gpio_task(void *arg)
{
    (void)arg;
    bool level = false;

    check_rejected(6U, DRV_GPIO_OUTPUT);    /* SPI flash */
    check_rejected(34U, DRV_GPIO_OUTPUT);   /* input only */
    check_rejected(40U, DRV_GPIO_INPUT);    /* does not exist */

    for (;;) {
        level = !level;
        drv_gpio_write(BSP_LED_GPIO, level);
        vTaskDelay(1);
        const bool read_back = drv_gpio_read(BSP_LED_GPIO);
        mw_console_printf("GPIO%u wrote %d read %d: %s, button %s\n", (unsigned)BSP_LED_GPIO,
                          level, read_back, level == read_back ? "OK" : "FAIL",
                          drv_gpio_read(BSP_BUTTON_GPIO) ? "released" : "pressed");
        vTaskDelay(PERIOD);
    }
}

int main(void)
{
    const mw_console_config_t console = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };

    status_t status = bsp_board_init();
    configASSERT(status == STATUS_OK);
    status = mw_console_init(&console);
    configASSERT(status == STATUS_OK);
    mw_console_printf("\napp_drv_gpio\n");

    const BaseType_t ok = xTaskCreate(gpio_task, "gpio", TASK_STACK, NULL, 2, NULL);
    configASSERT(ok == pdPASS);
    vTaskStartScheduler();
    configASSERT(0);
    return 0;
}
