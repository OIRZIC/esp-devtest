/*
 * Entry point, jumped to by the ESP32 ROM loader once the image is in RAM.
 * Leaves the ROM's stack and register windows, clears .bss, installs the
 * exception handlers and calls main().
 */
#include <xtensa/coreasm.h>
#include <xtensa/corebits.h>

    .section .text.startup, "ax"
    .literal_position
    .global  _start
    .type    _start, @function
    .align   4
_start:
    rsil    a2, 15
    movi    a2, 0
    wsr     a2, INTENABLE
    wsr     a2, CPENABLE
    rsync

    /* Restart from register window 0, with no older frames to spill. */
    movi    a2, 1
    movi    a3, 0
    wsr     a2, WINDOWSTART
    wsr     a3, WINDOWBASE
    rsync

    movi    a0, 0
    movi    a1, _stack_top
    movi    a2, _vector_table
    wsr     a2, VECBASE
    movi    a2, PS_WOE | PS_UM | PS_INTLEVEL(15)
    wsr     a2, PS
    rsync

    movi    a2, _bss_start
    movi    a3, _bss_end
    movi    a4, 0
1:  bgeu    a2, a3, 2f
    s32i    a4, a2, 0
    addi    a2, a2, 4
    j       1b
2:
    call4   platform_fault_install
    call4   main
3:  j       3b
    .size   _start, . - _start
