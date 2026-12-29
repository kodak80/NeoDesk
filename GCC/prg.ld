/* prg.ld - lays out a program the way mkprg.py wants it: text, data and BSS
   without gaps, from address 0. The first object file comes first. */
SECTIONS
{
  . = 0;
  .text :
  {
    *(.text .text.*)
    . = ALIGN(2);
    *(.rodata .rodata.*)
    . = ALIGN(2);
  }
  .data :
  {
    *(.data .data.*)
    . = ALIGN(2);
  }
  .bss (NOLOAD) :
  {
    *(.bss .bss.* COMMON)
    . = ALIGN(4);
    . += _StkSize;
    stack_end = .;
  }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
