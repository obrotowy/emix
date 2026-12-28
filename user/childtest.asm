BITS 32

push msg_end - msg
push msg
push 0
mov eax, 4
int 0x80
lp: jmp lp

msg: db "Welcome from child process", 10
msg_end: