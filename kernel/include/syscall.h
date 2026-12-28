#pragma once

#define SYS_FORK 2
#define SYS_READ 3
#define SYS_WRITE 4

#ifndef ASM_FILE
#include <stddef.h>
#include "x86/trap.h"
#include "console.h"

void syscall(struct trapframe* tf);
int sys_write(const void* sp);
int sys_read(const void* sp);
int sys_fork(const void* sp);
int argint(int i, const void* sp);
void* argptr(int i, const void* sp);
#endif