BITS 32

global _start, read, write, fork, execve, exit
extern main

section .text
_start:
  call main
  push eax
  call exit
lp: jmp lp

exit:
  mov eax, 1
  add esp, 4
  int 0x80
  sub esp, 4
  ret

fork:
  mov eax, 2
  add esp, 4
  int 0x80
  sub esp, 4
  ret

read:
  mov eax, 3
  add esp, 4
  int 0x80
  sub esp, 4
  ret

write:
  mov eax, 4
  add esp, 4
  int 0x80
  sub esp, 4
  ret

execve:
  mov eax, 11
  add esp, 4
  int 0x80
  sub esp, 4
  ret