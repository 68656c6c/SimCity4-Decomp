void *RZSTLAlloc(unsigned size);
struct G30M { void *p; G30M *F(int); };
#pragma code_seg(".text$004B5C80")
G30M *G30M::F(int) { p = 0; p = RZSTLAlloc(0x28); return this; }
#pragma code_seg()
