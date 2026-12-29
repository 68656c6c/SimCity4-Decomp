void __cdecl F5e5620(void*);
struct Pool { void Free(void *p); };
#pragma code_seg(".text$00545130")
void F545130(void *p, int sz) { if (p) { if (sz == 0x270) ((Pool*)0xb0a018)->Free(p); else F5e5620(p); } }
#pragma code_seg()
