typedef unsigned int u32;
struct O54 { char p[0x54]; u32 f54; };
struct A515220 { char p[0x98]; u32 f98; int F(O54 *o); };
#pragma code_seg(".text$00515220")
int A515220::F(O54 *o) { int r = -1; if (o) { u32 c = f98; if (c > 1 || (c = o->f54) > 0) r = c; } return r; }
#pragma code_seg()
