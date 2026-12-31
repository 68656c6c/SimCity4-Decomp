void RZSTLFree(void *block);

extern char PTR_FUN_00a80810[];
struct G13Buf { void *b; __forceinline ~G13Buf() { if (b) RZSTLFree(b); } };
struct G13Mem { void *vt; G13Buf buf; __forceinline ~G13Mem() { vt = PTR_FUN_00a80810; } };
struct G13DB { virtual void vv(); char pad_0x4[0xdc - 4]; ~G13DB(); };
struct G13Q : G13DB { virtual void vv(); G13Mem m; __forceinline ~G13Q() {} G13Q *del(unsigned char fl); };
#pragma code_seg(".text$0079D880")
G13Q *G13Q::del(unsigned char fl) { this->G13Q::~G13Q(); if (fl & 1) operator delete(this); return this; }
#pragma code_seg()




