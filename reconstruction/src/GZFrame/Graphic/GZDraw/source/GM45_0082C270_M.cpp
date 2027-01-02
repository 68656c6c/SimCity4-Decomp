struct G45F2 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void v6(); virtual void v7(); virtual void S(int a); };
struct G45F { char unknown_0x00[0x28]; G45F2 *o; char unknown_0x2c[0x1c]; int f48; void SetAlphaBlend(int a); };
#pragma code_seg(".text$0082C270")
void G45F::SetAlphaBlend(int a) { if (f48 != a) { f48 = a; if (o) o->S(a); } }
#pragma code_seg()
