#include "x86/multiboot2.h"
#include "x86/mmu.h"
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
extern kmain
extern boot_pdir
_start:
  cli
  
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

  ; Far jump into high address
  mov eax, kmain 
  jmp eax

  hang:
  hlt
  jmp hang


section .bss
  align 4096
  stack_bottom:
    resb 4096
  stack_top:
