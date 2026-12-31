void *RZSTLAlloc(unsigned size);
struct G58_00817EB0 { void *Alloc(unsigned n, int u); };
#pragma code_seg(".text$00817EB0")
void *G58_00817EB0::Alloc(unsigned n, int u) { if (n) return RZSTLAlloc(n * 24); return 0; }
#pragma code_seg()
