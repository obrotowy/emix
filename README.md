# emix
Simple OS, inspired by [xv6](https://pdos.csail.mit.edu/6.828/2012/xv6/book-rev7.pdf).

## What's implemented
- Interrupts
- Running single process, loaded via multiboot2 module
- Syscalls: read(stdin) and write(stdout) only
- Keyboard handling (available to read input via read() syscall)

## Ongoing work
- ELF Loading
- File System
- Providing libc for user-space apps
- Process Scheduling

## How to run?
```
make qemu
```