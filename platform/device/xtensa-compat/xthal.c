/* The few Xtensa HAL functions the FreeRTOS port calls, for the ESP32 core. */
#include <stdint.h>
#include <xtensa/config/core.h>
#include <xtensa/tie/xt_core.h>

const unsigned char Xthal_intlevel[XCHAL_NUM_INTERRUPTS] = { XCHAL_INT_LEVELS };

unsigned xthal_get_ccount(void)
{
    unsigned value;
    __asm__ volatile ("rsr.ccount %0" : "=a" (value));
    return value;
}

unsigned xthal_get_ccompare(int index)
{
    unsigned value = 0;
    switch (index) {
    case 0: __asm__ volatile ("rsr.ccompare0 %0" : "=a" (value)); break;
    case 1: __asm__ volatile ("rsr.ccompare1 %0" : "=a" (value)); break;
    case 2: __asm__ volatile ("rsr.ccompare2 %0" : "=a" (value)); break;
    }
    return value;
}

/* Writing CCOMPAREn also clears its pending interrupt. */
void xthal_set_ccompare(int index, unsigned value)
{
    switch (index) {
    case 0: __asm__ volatile ("wsr.ccompare0 %0; esync" :: "a" (value)); break;
    case 1: __asm__ volatile ("wsr.ccompare1 %0; esync" :: "a" (value)); break;
    case 2: __asm__ volatile ("wsr.ccompare2 %0; esync" :: "a" (value)); break;
    }
}

void xthal_interrupt_trigger(unsigned intnum)
{
    __asm__ volatile ("wsr.intset %0; rsync" :: "a" (1U << intnum));
}

void xthal_interrupt_clear(unsigned intnum)
{
    __asm__ volatile ("wsr.intclear %0; rsync" :: "a" (1U << intnum));
}
