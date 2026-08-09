ENTRY(_start)

SECTIONS {
  . = 0x80100000;

  .text ALIGN(4K) : AT(0x100000) {
    *(.multiboot)
    *(.text)
  }
  .rodata : {
    *(.rodata)
  }

  . = ALIGN(4K);
  PROVIDE (data = .);
  .data : {
    *(.data)
  }
  .bss : {
    *(COMMON)
    *(.bss)
  }
  PROVIDE (end = .);
}