; switchpd(uint32_t pd) (physical address of pd)

global switchpd

switchpd:
  mov eax, dword [esp+4]
  mov cr3, eax
  ret