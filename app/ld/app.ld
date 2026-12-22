ENTRY(Reset_Handler)

MEMORY
{
    FLASH_R (rx) : ORIGIN = 0x80008000 LENGTH = 480K
    SRAM (rwx) : ORIGIN = 0x20000000 LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isrr_vector))
    } > FLASH_R

    .text :
    {
        *(.text*)
        *(.rodata)
        . = ALIGN(4);
    } > FLASH_R
    
    _isdata = LOADADDR(.data);
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT > FLASH_R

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
