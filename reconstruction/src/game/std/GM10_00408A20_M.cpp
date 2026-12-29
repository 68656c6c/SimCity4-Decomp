struct Rng { int a, b; };
struct H8 { int x, y, z; H8* ctor(Rng* r); void Init(int a, int b, Rng** pr); };
#pragma code_seg(".text$00408A20")
H8* H8::ctor(Rng* r) { x = 0; y = 0; z = 0; Init(r->a, r->b, &r); return this; }
#pragma code_seg()
