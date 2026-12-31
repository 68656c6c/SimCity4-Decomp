void *RZSTLAlloc(unsigned size);
struct G30L { void *p; G30L *F(int); };
#pragma code_seg(".text$0041D990")
G30L *G30L::F(int) { p = 0; p = RZSTLAlloc(0x14); return this; }
#pragma code_seg()
