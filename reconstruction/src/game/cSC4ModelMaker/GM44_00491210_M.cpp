void __cdecl RZSTLFree(void*);
struct G44D { char unknown_0x00[0xc]; void* p; void Base(); void F(); };
#pragma code_seg(".text$00491210")
void G44D::F() { if (p) RZSTLFree(p); Base(); }
#pragma code_seg()
