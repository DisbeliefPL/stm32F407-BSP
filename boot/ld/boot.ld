ENTRY(Reset_Handler)

MEMORY
{
    FLASH_BL(rx) : ORIGIN = 0x08000000 LENGTH = 16K
    SRAM (rwx) : ORIGIN = 0x20000000 LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH_BL

    .text :
    {
        *(.text*)
        *(.rodata)
        . = ALIGN(4);
    } > FLASH_BL

    _isdata = LOADADDR(.data);
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT > FLASH_BL

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM
}
