/*
 * GCC replacement for the xt_core.h/xt_interrupt.h headers that ship only with
 * Cadence's own compiler. Provides just what the FreeRTOS Xtensa port uses.
 */
#ifndef XT_CORE_COMPAT_H
#define XT_CORE_COMPAT_H

#include <stdint.h>

#define XT_NOP()    __asm__ volatile ("nop")
#define XT_MEMW()   __asm__ volatile ("memw" ::: "memory")
#define XT_ISYNC()  __asm__ volatile ("isync" ::: "memory")
#define XT_RSYNC()  __asm__ volatile ("rsync" ::: "memory")
#define XT_WAITI(l) __asm__ volatile ("waiti " #l ::: "memory")

/* Level must be a literal. Returns the previous PS. */
#define XT_RSIL(l) __extension__ ({ \
    uint32_t ps_; __asm__ volatile ("rsil %0, " #l : "=a" (ps_) :: "memory"); ps_; })

static inline uint32_t XT_RSR_PS(void)
{
    uint32_t ps;
    __asm__ volatile ("rsr.ps %0" : "=a" (ps) :: "memory");
    return ps;
}

static inline void XT_WSR_PS(uint32_t ps)
{
    __asm__ volatile ("wsr.ps %0" :: "a" (ps) : "memory");
}

static inline void XT_WSR_INTENABLE(uint32_t mask)
{
    __asm__ volatile ("wsr.intenable %0" :: "a" (mask) : "memory");
}

/* Interrupt level helpers added in later Xtensa HAL releases. */
static inline uint32_t xthal_intlevel_set(uint32_t level)
{
    uint32_t ps = XT_RSR_PS();
    XT_WSR_PS((ps & ~0xFU) | level);
    XT_RSYNC();
    return ps & 0xFU;
}

/* Raises the level to at least `level`; returns the previous level. */
static inline uint32_t xthal_intlevel_set_min(uint32_t level)
{
    uint32_t old = XT_RSR_PS() & 0xFU;
    if (old < level) {
        xthal_intlevel_set(level);
    }
    return old;
}

#endif
