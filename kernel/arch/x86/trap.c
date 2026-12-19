#include "x86/trap.h"
#include "kio.h"
#include "syscall.h"
#include "x86/pic.h"
#include "x86/drivers/timer.h"
#include "x86/drivers/kbd.h"

extern void exception_handler(unsigned int);

void trap(struct trapframe *tf) {
  switch (tf->trapno) {
    case T_SYSCALL:
      syscall(tf);
      break;
    case T_IRQ1_KBD:
      kbd_handler();
      PIC_sendEOI(1);
      break;

    default:
      exception_handler(tf->trapno);
      break;
  }
}
