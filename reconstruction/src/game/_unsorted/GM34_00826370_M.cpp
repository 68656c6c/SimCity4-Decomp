typedef unsigned int u32;
void __cdecl F5e5620(u32);
struct A826370 { char p[0x3c]; u32 f; bool F(); };
#pragma code_seg(".text$00826370")
bool A826370::F() { F5e5620(f); f = 0; return true; }
#pragma code_seg()
