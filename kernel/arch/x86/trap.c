#include "x86/trap.h"
#include "kio.h"
#include "syscall.h"
extern void exception_handler(unsigned int);

void trap(struct trapframe *tf) {
  if (tf->trapno < T_IRQ0_TIMER) {
    exception_handler(tf->trapno);
  }
  if (tf->trapno == T_SYSCALL) {
    syscall(tf);
  }
}