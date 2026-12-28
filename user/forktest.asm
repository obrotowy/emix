BITS 32

_start:
  ; eax = fork()
  mov eax, 2
  int 0x80

  cmp eax, 0
  je child
parent:
  mov eax, 4
  push end_str - parent_str
  push parent_str
  push 0
  int 0x80
  inf_lp: jmp inf_lp
child:
  push parent_str - child_proc
  push child_proc
  mov eax, 11
  int 0x80
  mov word [0x800B8000], 0x4141 ; Should not be executed, results in page fault if so
  jmp inf_lp
child_proc: db 0x6a, 0x1b, 0x68, 0x19, 0x00, 0x00, 0x00, 0x6a, 0x00
  db 0xb8, 0x04, 0x00, 0x00, 0x00, 0xcd, 0x80, 0x6a, 0x00, 0xb8, 0x01, 0x00, 0x00, 0x00
  db 0xcd, 0x80, "Welcome from child process", 10
parent_str: db "Welcome from parent proecss", 10
end_str: