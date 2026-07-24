#ifndef ASM_FILE
#include <stdint.h>
typedef uint64_t gate_desc_t;

void init_idt();
struct IDTR {
  uint16_t size;
  void* offset;
} __attribute__((packed)) ;
#endif