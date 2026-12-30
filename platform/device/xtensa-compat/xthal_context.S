/*
 * Save/restore of the non-coprocessor extra registers (THREADPTR, MAC16,
 * double-precision helpers) for the FreeRTOS context switch.
 *
 * The port reaches these with call0, so they must return with ret and must not
 * use entry/retw. a2 = save area; a3-a5 may be destroyed.
 */
#include <xtensa/coreasm.h>

    .text
    .global xthal_save_extra_nw
    .type   xthal_save_extra_nw, @function
    .align  4
xthal_save_extra_nw:
    xchal_extra_store_funcbody
    ret
    .size   xthal_save_extra_nw, . - xthal_save_extra_nw

    .global xthal_restore_extra_nw
    .type   xthal_restore_extra_nw, @function
    .align  4
xthal_restore_extra_nw:
    xchal_extra_load_funcbody
    ret
    .size   xthal_restore_extra_nw, . - xthal_restore_extra_nw
