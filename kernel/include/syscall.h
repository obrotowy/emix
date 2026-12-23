#define SYS_READ 0
#define SYS_WRITE 1

#ifndef ASM_FILE
#include <stddef.h>
#include "x86/trap.h"

void syscall(struct trapframe* tf);
unsigned sys_write(const void* sp);
unsigned sys_read(const void* sp);
int argint(int i, const void* sp);
void* argptr(int i, const void* sp);
#endif