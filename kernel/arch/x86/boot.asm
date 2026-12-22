#include "x86/multiboot2.h"
#include "x86/mem.h"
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
global isr_stub
extern kmain
extern boot_pdir
extern GDT
_start:
  cli
  ; push multiboot args into kmain
  mov esp, VTOP(stack_top)
  add ebx, 0x80000000   ; PTOV
  push ebx
  push eax

  ; Setup 4MB pages
  mov eax, cr4
  or eax, CR4_PSE
  mov cr4, eax

  ; Set page directory
  mov eax, VTOP(boot_pdir)
  mov cr3, eax

  ; Enable paging
  mov eax, cr0
  or eax, (CR0_PE | CR0_PG)
  mov cr0, eax

  ; Initialize stack
  mov esp, stack_top
  sub esp, 8
  mov edx, GDT
  mov eax, GDT
  shl eax, 16
  or eax, (6*8-1)
  shr edx, 16
  push edx
  push eax
  lgdt [esp]
  add esp, 4  ; eax will be passed as return address, kmain wont return anyway

  jmp 0x08:.reload_CS
.reload_CS:
  mov ax, 0x10
  mov ds, ax
  mov es, ax
  mov fs, ax
  mov gs, ax
  mov ss, ax

  ; Far jump into high address
  mov eax, kmain 
  jmp eax

  hang:
  hlt
  jmp hang

  stack_bottom:
    resb 4096
  stack_top:

