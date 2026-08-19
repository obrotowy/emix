global ctx_sw

; ctx_sw(struct ctx** old, struct ctx* new)
ctx_sw:
  ; load args into eax and edx
  mov eax, [esp+4]
  mov edx, [esp+8]

  ; save old registers
  push ebp
  push ebx
  push esi
  push edi

  ; switch stacks
  mov [eax], esp
  mov esp, edx
  
  ; load new registers
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret