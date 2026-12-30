/* Everything runs from internal RAM: the ROM loader copies the image there. */
ENTRY(_start)

MEMORY
{
    iram (rx)  : ORIGIN = 0x40080000, LENGTH = 128K
    dram (rw)  : ORIGIN = 0x3FFB0000, LENGTH = 192K   /* ROM data starts at 0x3FFE0000 */
}

_main_stack_size = 4K;

SECTIONS
{
    /* Offsets are fixed by the CPU (XCHAL_*_VECOFS in core-isa.h). */
    .vectors ORIGIN(iram) :
    {
        _vector_table = ABSOLUTE(.);
        KEEP(*(.WindowVectors.text))
        . = 0x180;  KEEP(*(.Level2InterruptVector.text))
        . = 0x1C0;  KEEP(*(.Level3InterruptVector.text))
        . = 0x200;  KEEP(*(.Level4InterruptVector.text))
        . = 0x240;  KEEP(*(.Level5InterruptVector.text))
        . = 0x280;  KEEP(*(.DebugExceptionVector.text))
        . = 0x2C0;  KEEP(*(.NMIExceptionVector.text))
        . = 0x300;  KEEP(*(.KernelExceptionVector.text))
        . = 0x340;  KEEP(*(.UserExceptionVector.text))
        . = 0x3C0;  KEEP(*(.DoubleExceptionVector.text))
        . = 0x400;
    } > iram

    .text :
    {
        *(.literal .literal.* .text .text.*)
        . = ALIGN(4);
    } > iram

    .data : ALIGN(16)
    {
        *(.rodata .rodata.*)
        *(.data .data.*)
        . = ALIGN(4);
    } > dram

    .bss (NOLOAD) : ALIGN(16)
    {
        _bss_start = ABSOLUTE(.);
        *(.bss .bss.* COMMON)
        . = ALIGN(16);
        _bss_end = ABSOLUTE(.);
    } > dram

    .stack (NOLOAD) : ALIGN(16)
    {
        . += _main_stack_size;
        _stack_top = ABSOLUTE(.);
    } > dram

    /* Catch vector literals that would land out of l32r range. */
    .stray_literals : { *(.*Vector.literal .WindowVectors.literal) }
    ASSERT(SIZEOF(.stray_literals) == 0, "vector literals need placement")

    /DISCARD/ : { *(.eh_frame .eh_frame.* .xt.prop .xt.prop.* .xt.lit .xt.lit.*) }
}
