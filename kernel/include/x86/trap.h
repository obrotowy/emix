#define T_SYSCALL 0x80
#define T_IRQ0_TIMER 32
#define T_IRQ1_KBD 33

#ifndef ASM_FILE
#include <stdint.h>
struct trapframe {
  // registers as pushed by pusha
  uint32_t edi;
  uint32_t esi;
  uint32_t ebp;
  uint32_t oesp;      // useless & ignored
  uint32_t ebx;
  uint32_t edx;
  uint32_t ecx;
  uint32_t eax;

  // rest of trap frame
  uint16_t es;
  uint16_t padding1;
  uint16_t ds;
  uint16_t padding2;
  uint32_t trapno;

  // below here defined by x86 hardware
  uint32_t err;
  uint32_t eip;
  uint16_t cs;
  uint16_t padding5;
  uint32_t eflags;

  // below here only when crossing rings, such as from user to kernel
  uint32_t esp;
  uint16_t ss;
  uint16_t padding6;
};

extern void trap_ret();
extern void trap_entry();

#else
extern trap
#endif

