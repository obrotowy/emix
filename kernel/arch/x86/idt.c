#include "x86/idt.h"

extern void* int_vectors[];
volatile __attribute__((aligned(4096))) static gate_desc_t IDT[256];


const gate_desc_t GATE(void* offset, uint16_t seg, uint8_t type, uint8_t dpl) {
  return (((uint64_t)((uint32_t)(offset) & 0xFFFF))          \
  | ((uint64_t)(seg)    << 16)               \
  | ((uint64_t)(type)   << 40)               \
  | ((uint64_t)(dpl)    << 45)               \
  | ((uint64_t)1        << 47)               \
  | ((uint64_t)((uint32_t)(offset) >> 16) << 48));
} 


void init_idt() {
  for (int i = 0; i<256; ++i)
    IDT[i] = GATE(int_vectors[i], 0x8, 0xE, DPL_KERN);
  IDT[0x80] = GATE(int_vectors[0x80], 0x8, 0xE, DPL_USER);
  struct IDTR  idtr = {
    .size = 256 * 8 - 1,
    .offset = (void*)IDT
  };

  asm volatile (
    ".intel_syntax noprefix;"
    "lidt [%0]"
    :
    : "m"(idtr)
    :
  );
}