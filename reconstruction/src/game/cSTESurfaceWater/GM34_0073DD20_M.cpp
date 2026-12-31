typedef unsigned int u32;
struct Node7 { Node7 *n, *p; };
void *RZSTLAlloc(unsigned size);
struct G73DD20 { Node7 *h; G73DD20 *C(int); };
#pragma code_seg(".text$0073DD20")
G73DD20 *G73DD20::C(int) { h = 0; Node7 *x = (Node7*)RZSTLAlloc(0x10); x->n = (Node7*)x; x->p = x; h = x; return this; }
#pragma code_seg()
