typedef unsigned int u32;
struct A826370 { char p[0x3c]; u32 f; bool F(); };
#pragma code_seg(".text$00826370")
bool A826370::F() { operator delete((void *)f); f = 0; return true; }
#pragma code_seg()
