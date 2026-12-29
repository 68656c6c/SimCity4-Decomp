//@@block 005BD670
 typedef unsigned short wchar_t;
#define true 1
#define false 0
struct El_005BD670 { int a, b, c, d, e; };
struct Vec_005BD670 { El_005BD670 *begin; El_005BD670 *end; };
struct C5B_005BD670 {
  virtual int s0_005BD670(); virtual int s1(); virtual int s2(); virtual int s3_005BD670(); virtual int s4_005BD670(); virtual int s5_005BD670(); virtual int s6_005BD670(); virtual int s7_005BD670(); virtual int s8_005BD670();
  virtual void Reserve(unsigned n);
  virtual int s10_005BD670(); virtual int s11_005BD670(); virtual int s12_005BD670(); virtual int s13_005BD670();
  virtual void Add(int v);
};
void FUN_005da520_005BD670(C5B_005BD670 *t, El_005BD670 *e);
#pragma code_seg(".text$005BD670")
C5B_005BD670 * FUN_005bd670_005BD670(C5B_005BD670 *self, Vec_005BD670 *v)
{
    unsigned n = v->end - v->begin;
    self->Reserve(n);
    for (unsigned i = 0; i < n; i++) {
        El_005BD670 *el = &v->begin[i];
        FUN_005da520_005BD670(self, el);
        self->Add(el->c);
    }
    return self;
}
#pragma code_seg()






