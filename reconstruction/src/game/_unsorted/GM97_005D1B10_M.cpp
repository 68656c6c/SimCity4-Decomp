struct G97E_S3_005D1B10 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();  virtual bool V24(void *p); };
struct G97E_5D1B10_005D1B10 { virtual void vv0(); char ok; char unknown_0x05[3]; G97E_S3_005D1B10 *s; int GetGZStr(void *p); };
#pragma code_seg(".text$005D1B10")
int G97E_5D1B10_005D1B10::GetGZStr(void *p)
{
    int r;
    if (ok && s->V24(p)) r = true; else r = false;
    ok = (char)r;
    return r;
}
#pragma code_seg()
