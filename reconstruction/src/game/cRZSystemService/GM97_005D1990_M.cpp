struct G97E_S_005D1990 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10();  virtual bool V11(void *p); virtual void x12(); virtual bool V13(void *p); virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8(); virtual void e9();  virtual bool V24(void *p); };
struct G97E_5D1990_005D1990 { virtual void vv0(); char ok; char unknown_0x05[3]; G97E_S_005D1990 *s; int GetSint16(void *p); };
#pragma code_seg(".text$005D1990")
int G97E_5D1990_005D1990::GetSint16(void *p)
{
    int r;
    if (ok && s->V11(p)) r = true; else r = false;
    ok = (char)r;
    return r;
}
#pragma code_seg()
