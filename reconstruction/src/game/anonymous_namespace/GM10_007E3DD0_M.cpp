struct R7 { char pad_0xad[0x8c]; int c8c; char pad_0xad2[0x10]; int ca0; };
struct B7 { void f(R7* r); };
#pragma code_seg(".text$007E3DD0")
void B7::f(R7* r) { r->c8c--; r->ca0 -= 4; }
#pragma code_seg()
