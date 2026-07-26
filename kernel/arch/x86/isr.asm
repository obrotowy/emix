global isr_stub_table
extern exception_handler

%assign i 0
%rep 32
isr_stub_%+i:
  push i
  call exception_handler
  add esp, 4
  iret
%assign i i+1
%endrep

isr_stub_table:
%assign i 0 
%rep    32 
    dd isr_stub_%+i
%assign i i+1 
%endrep