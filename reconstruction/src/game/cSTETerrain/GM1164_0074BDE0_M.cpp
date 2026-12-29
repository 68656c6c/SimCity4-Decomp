//@@block 0074BDE0

struct G144I_0074BDE0 {
  virtual void s0();
  virtual void s1();
  virtual void s2();
  virtual void s3();
  virtual void s4();
  virtual void s5();
  virtual void s6();
  virtual void s7();
  virtual void s8();
  virtual void GetN(unsigned *n);
  virtual void s10();
  virtual void s11();
  virtual void Put(int *p);
};
struct G144O_0074BDE0 {
    int a, b; G144I_0074BDE0 *i; unsigned short ver; unsigned short pad;
    G144O_0074BDE0(int s, unsigned id1, unsigned id2, int *p);
    bool Ok();
    ~G144O_0074BDE0();
};
struct G144V_0074BDE0 { int *data; void Resize(unsigned n, int *fill); };
#pragma code_seg(".text$0074BDE0")
unsigned char __stdcall G144_0074BDE0(unsigned base, int s, G144V_0074BDE0 *v)
{
    unsigned char r = 0;
    G144O_0074BDE0 o(s, 0xa9dd6ff4, 0xe98f9525, (int *)(base + 100));
    if (o.Ok())
    {
        if (o.ver == 1)
        {
            unsigned * a_128 = &base;
            o.i->GetN(a_128);
            *(float *)&s = 0.0f;
            v->Resize(base, &s);
            for (unsigned k = 0; k < base; k++)
            {
                o.i->Put(v->data + k);
            }
            r = 1;
        }
    }
    return r;
}
#pragma code_seg()



