# mw_console

Prints log messages over UART, safe to use from several tasks at once.

```c
const mw_console_config_t config = { .uart = BSP_CONSOLE_UART, .baud = BSP_CONSOLE_BAUD };
const status_t status = mw_console_init(&config);
configASSERT(status == STATUS_OK);
mw_console_printf("value=%d\n", 42);
```

- Depends on: `drv_uart`
- Demo: `app_mw_console`
- No `%f`; at most 159 characters per call; do not call from an interrupt.
