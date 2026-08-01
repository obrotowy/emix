#include "x86/trap.h"
#include "kio.h"
extern void exception_handler(unsigned int);

void trap(struct trapframe *tf) {
  if (tf->trapno < 32) {
    exception_handler(tf->trapno);
  }
}