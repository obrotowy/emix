global int_vectors
extern trap_entry

%assign i 0
%rep 256
int_vector_%+i:
%if i != 8 && i != 10 && i != 11 && i != 12 && i != 13 && i != 14 && i != 17
  push 0
%endif
  push i
  jmp trap_entry
  add esp, 4
  iret
%assign i i+1
%endrep

int_vectors:
%assign i 0 
%rep    256
    dd int_vector_%+i
%assign i i+1 
%endrep