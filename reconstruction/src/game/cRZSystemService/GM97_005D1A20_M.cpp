struct G97E_S2_005D1A20 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12();  virtual bool V13(void *p); };
struct G97E_5D1A20_005D1A20 { virtual void vv0(); char ok; char unknown_0x05[3]; G97E_S2_005D1A20 *s; int GetUint32(void *p); };
#pragma code_seg(".text$005D1A20")
int G97E_5D1A20_005D1A20::GetUint32(void *p)
{
    int r;
    if (ok && s->V13(p)) r = true; else r = false;
    ok = (char)r;
    return r;
}
#pragma code_seg()
