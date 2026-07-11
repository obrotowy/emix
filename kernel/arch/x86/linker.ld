ENTRY(_start)

SECTIONS {
  . = 0x80100000;

  .text ALIGN(4K) : AT(0x100000) {
    *(.multiboot)
    *(.text)
  }

  .bss BLOCK(4K) : ALIGN(4K) {
    *(COMMON)
    *(.bss)
  }
}