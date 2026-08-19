#include "x86/gdt.h"
#include "x86/trap.h"

global trap_entry
global trap_ret

trap_entry:
  ; trap frame
  push ds
  push es
  pusha

  ; set segments
  mov ax, SEG_KDATA << 3
  mov ds, ax
  mov es, ax

  push esp
  call trap
  add esp, 4

trap_ret:
  popa
  pop es
  pop ds
  add esp, 8
  iret