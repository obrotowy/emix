#include <x86/pic.h>

#define IRQ1_OFFSET 0x20
#define IRQ2_OFFSET 0x28
#define MPIC_MASK 0xFF
#define SPIC_MASK 0xFF

void PIC_sendEOI(uint8_t irq) {
  if (irq >= 8)
    outb(PIC2_CMD, PIC_EOI);
  outb(PIC1_CMD, PIC_EOI);
}

void PIC_remap(int offset1, int offset2) {
  // ICW stands for Initialisation Command Word
  // ICW1_ICW4 bit indicates that initialization sequence
  // consists of 4 cmd words
  
  // ICW1: Send init cmd to both PICs
  outb(PIC1_CMD, ICW1_INIT | ICW1_ICW4);
  io_wait();
  outb(PIC2_CMD, ICW1_INIT | ICW1_ICW4);
  io_wait();

  // ICW2: Set vector offset
  outb(PIC1_DATA, offset1); // on Master PIC
  io_wait();
  outb(PIC2_DATA, offset2); // on Slave PIC
  io_wait();

  // ICW3: Cascade PICs setup
  outb(PIC1_DATA, 1 << CASCADE_IRQ); // IRQ2 - slave PIC
  io_wait();
  outb(PIC2_DATA, CASCADE_IRQ);
  io_wait();

  // ICW4: Tell PICs to use 8086 mode
  outb(PIC1_DATA, ICW4_8086);
  io_wait();
  outb(PIC2_DATA, ICW4_8086);
  io_wait();
}

static inline void PIC1_set_mask(uint8_t mask) {
  outb(PIC1_DATA, mask);
}

static inline void PIC2_set_mask(uint8_t mask) {
  outb(PIC2_DATA, mask);
}

void init_PIC() {
  PIC_remap(IRQ1_OFFSET, IRQ2_OFFSET);
  PIC1_set_mask(MPIC_MASK);
  PIC2_set_mask(SPIC_MASK);
}