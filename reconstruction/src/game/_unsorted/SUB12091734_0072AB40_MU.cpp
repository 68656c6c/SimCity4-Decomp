int FUN_005d99a0_0072AB40(...);
struct VecI_0072AB40 { int *b; int *e; int *c; };
struct Strm_0072AB40 { virtual int s0_0072AB40(); virtual int s1(); virtual int s2(); virtual int s3_0072AB40(); virtual int s4_0072AB40(); virtual int s5_0072AB40(); virtual int s6_0072AB40();
  virtual int Begin(int); virtual int s8_0072AB40(); virtual int Put(int); virtual int s10_0072AB40(); virtual int s11_0072AB40(); virtual int s12_0072AB40(); virtual int s13_0072AB40();
  virtual int s14_0072AB40(); virtual int s15_0072AB40(); virtual int s16_0072AB40(); virtual int s17_0072AB40(); virtual bool End(); };
void FUN_005d99a0_0072AB40(Strm_0072AB40 *s, int v);
struct C72AB_0072AB40 { char pad_0xad[0x48]; VecI_0072AB40 *b; VecI_0072AB40 *e; char Write(Strm_0072AB40 *s); };
#pragma code_seg(".text$0072AB40")
char C72AB_0072AB40::Write(Strm_0072AB40 *s)
{
    s->Begin(1);
    int n = e - b;
    int m;
    if (n != 0) m = b->e - b->b; else m = 0;
    s->Put(n);
    s->Put(m);
    for (VecI_0072AB40 *v = b; v != e; v++)
        for (int *p = v->b; p != v->e; p++)
            FUN_005d99a0_0072AB40(s, *p);
    return !s->End();
}
#pragma code_seg()
// submitted: q1-c; model claude-opus-5-5
