BITS 32

push msg_end - msg
push msg
push 0
mov eax, 4
int 0x80
push 0
mov eax, 1
int 0x80

msg: db "Welcome from child process", 10
msg_end: