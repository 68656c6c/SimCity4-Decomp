struct G36A2 { char unknown_0x00[0x24]; bool f24; bool F(); };
struct G36A3 { char unknown_0x00[0x38]; int f38; bool F(int *out); };
struct G36A4 { char unknown_0x00[0x50]; int f50; bool F(int *out); };
struct G36A5 { char unknown_0x00[0x10c]; int f10c; void G(int n); void F(); };
struct G36B { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct G36VA : virtual G36B { virtual void a(); };
struct G36H { G36VA *p; void F(); };
#pragma code_seg(".text$007AA2E0")
bool G36A2::F() { return f24 = true; }
#pragma code_seg(".text$00472940")
bool G36A3::F(int *out) { if (f38 == -1) return false; *out = f38; return true; }
#pragma code_seg(".text$005ECAC0")
bool G36A4::F(int *out) { if (f50 == -1) return false; *out = f50; return true; }
#pragma code_seg(".text$007CD6A0")
void G36A5::F() { G(( f10c + 1) % 4); }
#pragma code_seg(".text$004201B0")
void G36H::F() { if (p) p->Rel(); }
#pragma code_seg()
