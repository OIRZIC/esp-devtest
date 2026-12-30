/* Everything that ends in a halt: CPU exceptions, failed asserts and FreeRTOS hooks. */
#include "platform_fault.h"

#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/reent.h>
#include <xtensa/config/core.h>

#include "FreeRTOS.h"
#include "task.h"
#include "xtensa_api.h"

#include "regs/uart_regs.h"

extern xt_exc_handler xt_exception_table[XCHAL_EXCCAUSE_NUM];
extern void xt_unhandled_exception(XtExcFrame *frame);

/* Own UART0 output, so that faults are reported whatever state the drivers are in. */
static void put_char(char c)
{
    while (UART_STATUS_TXFIFO(UART_STATUS(0U)) >= 126U) {
    }
    UART_FIFO(0U) = (uint8_t)c;
}

static void put_string(const char *s)
{
    for (; *s != '\0'; s++) {
        if (*s == '\n') {
            put_char('\r');
        }
        put_char(*s);
    }
}

static void put_hex(uint32_t value)
{
    for (int shift = 28; shift >= 0; shift -= 4) {
        put_char("0123456789abcdef"[(value >> shift) & 0xFU]);
    }
}

static void __attribute__((noreturn)) halt(void)
{
    (void)XT_RSIL(15);
    for (;;) {
    }
}

static void exception_handler(XtExcFrame *frame)
{
    (void)XT_RSIL(15);
    put_string("\n*** exception: cause=0x");
    put_hex((uint32_t)frame->exccause);
    put_string(" pc=0x");
    put_hex((uint32_t)frame->pc);
    put_string(" addr=0x");
    put_hex((uint32_t)frame->excvaddr);
    const long *regs = &frame->a0;
    for (int i = 0; i < 16; i++) {
        put_string((i % 4) == 0 ? "\n  " : "  ");
        put_hex((uint32_t)regs[i]);
    }
    put_string("  (a0-a15)\n");
    halt();
}

void platform_fault_install(void)
{
    /* Leave the causes that the port handles itself. */
    for (uint32_t cause = 0; cause < XCHAL_EXCCAUSE_NUM; cause++) {
        if (xt_exception_table[cause] == xt_unhandled_exception) {
            xt_set_exception_handler(cause, exception_handler);
        }
    }
}

void assert_failed(const char *file, int line)
{
    (void)XT_RSIL(15);
    put_string("\n*** assert failed: ");
    put_string(file);
    put_string(" line 0x");
    put_hex((uint32_t)line);
    put_string("\n");
    halt();
}

/* The port calls exit() on an interrupt that has no handler. */
void exit(int code)
{
    (void)code;
    (void)XT_RSIL(15);
    put_string("\n*** unhandled interrupt\n");
    halt();
}

/* No C library heap: use pvPortMalloc(), not malloc(). */
void *_sbrk_r(struct _reent *reent, ptrdiff_t increment)
{
    (void)increment;
    reent->_errno = ENOMEM;
    return (void *)-1;
}

void vApplicationMallocFailedHook(void)
{
    (void)XT_RSIL(15);
    put_string("\n*** FreeRTOS heap exhausted\n");
    halt();
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    (void)XT_RSIL(15);
    put_string("\n*** stack overflow in task ");
    put_string(name);
    put_string("\n");
    halt();
}
