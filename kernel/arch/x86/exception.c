#include <kio.h>

const char* msgs[] = {
  "Division Error",
  "Debug",
  "Non-Maskable Interrupts",
  "Breakpoint",
  "Overflow",
  "Bound Range Exceeded",
  "Invalid Opcode",
  "Device Not Available",
  "Double Fault",
  "-",
  "Invalid TSS",
  "Segment Not Present",
  "Stack-Segment Fault",
  "General Protection Fault",
  "Page Fault",
  "Reserved",
  "x87 FP Exception",
  "Alignment Check",
  "Machine Check",
  "SIMD FP Exception",
  "Virtualization Exception",
  "Control Protection Exception"
};

void exception_handler(unsigned int i) {
  kputs(msgs[i]);
  for (;;);
}