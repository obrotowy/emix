%include "boot/multiboot2.inc"

HEADER_LENGTH equ header_end - header_start

section .multiboot
align 8
header_start:
  dd MULTIBOOT2_HEADER_MAGIC
  dd MULTIBOOT_ARCHITECTURE_I386
  dd HEADER_LENGTH
  dd -(MULTIBOOT2_HEADER_MAGIC + MULTIBOOT_ARCHITECTURE_I386 + HEADER_LENGTH)
  dd MULTIBOOT_HEADER_TAG_END
header_end:

section .text
global _start
_start:
  cli
  mov esp, stack_top
  mov word [0xB8000], 0x4141
  hang:
  hlt
  jmp hang

section .bss
  align 4096
  stack_bottom:
    resb 4096
  stack_top:
