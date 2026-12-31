void RZSTLFree(void *block);
struct G51B_00583720 { void D(); };
struct G51X_00583720 { char unknown_0x00[0xc]; void* a; char unknown_0x10[0x24]; void* b; void F(); };
#pragma code_seg(".text$00583720")
void G51X_00583720::F() { if (b) RZSTLFree(b); if (a) RZSTLFree(a); ((G51B_00583720*)this)->D(); }
#pragma code_seg()
