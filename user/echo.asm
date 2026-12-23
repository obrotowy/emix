BITS 32

push msg_end - msg
push msg
push 0
mov eax, 0x1
int 0x80
add esp, 12
; char buf[128]
  sub esp, 128
  mov ebx, esp
loop:
; n = read(0, buf, 128)
  push 128
  push ebx
  push 0
  mov eax, 0
  int 0x80
  add esp, 12
  cmp eax, 0
  je loop
; write(0, buf, n)
  push eax
  push ebx
  push 0
  mov eax, 1
  int 0x80
  add esp, 12
jmp loop
  


msg:
  db "Hello from init process!", 10
msg_end: