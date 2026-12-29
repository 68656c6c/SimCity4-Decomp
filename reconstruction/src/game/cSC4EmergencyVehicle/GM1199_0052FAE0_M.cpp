//@@block 0052FAE0
struct S131_0052FAE0 { virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void R5(void *p); virtual void p50(); virtual void R7(void *p); virtual void p51(); virtual void R9(void *p); };
void __cdecl C5da550_0052FAE0(S131_0052FAE0 *s, void *p);
void __cdecl C5d9730_0052FAE0(S131_0052FAE0 *s, unsigned id, void *p, int z);
struct D131_0052FAE0 {
  char pad_0xad[0x2b0]; char f2b0[0xc]; char f2bc[4]; short f2c0; short f2c2; int f2c4;
  bool Base(S131_0052FAE0 *s);
  bool Read(S131_0052FAE0 *s);
};
#pragma code_seg(".text$0052FAE0")
bool D131_0052FAE0::Read(S131_0052FAE0 *s)
{
    short t;
    s->R7(&t);
    if (!(t == 2))
    {
        return false;
    }
    bool ok = Base(s);
    if (ok)
    {
        int x;
        C5da550_0052FAE0(s, f2b0);
        C5d9730_0052FAE0(s, 0x26bb767e, f2bc, 0);
        s->R5(&f2c0);
        s->R7(&f2c2);
        s->R9(&x);
        f2c4 = x;
    }
    return ok;
}
#pragma code_seg()




