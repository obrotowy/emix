#define SYS_WRITE 2

#ifndef ASM_FILE
#include <stddef.h>
#include "x86/trap.h"

void syscall(struct trapframe* tf);
size_t sys_write(const void* sp);
int argint(int i, const void* sp);
void* argptr(int i, const void* sp);
#endif