//@@block 00691050
void __cdecl G133_00691050Free_0090cf63_00691050(void *p);
struct G133_AP_00691050 { unsigned *c; G133_AP_00691050(unsigned *x) : c(x) {} };
struct G133_00691050VecB_00691050 { unsigned *b, *e; G133_AP_00691050 c; G133_00691050VecB_00691050() : b(0), e(0), c(0) {} ~G133_00691050VecB_00691050() { if (b) G133_00691050Free_0090cf63_00691050(b); } };
struct G133_00691050Vec_00691050 : G133_00691050VecB_00691050 { };
struct G133_00691050Obj_00691050 { G133_00691050Obj_00691050 *Init_005fde50(unsigned id); };
void *__cdecl G133_00691050Alloc_005fd840_00691050(int n);
void __cdecl G133_00691050Get_005ff510_00691050(void *o, unsigned id, G133_00691050Vec_00691050 *v);
void __cdecl G133_00691050Set_005fe6b0_00691050(void *o, unsigned id, G133_00691050Vec_00691050 *v);
struct G133_00691050Tgt_00691050 {
  virtual void d0_00691050();
  virtual void d1_00691050();
  virtual void d2_00691050();
  virtual void d3_00691050();
  virtual void d4_00691050();
  virtual void d5_00691050();
  virtual void d6_00691050();
  virtual void d7_00691050();
  virtual void d8_00691050();
  virtual void d9_00691050();
  virtual void d10_00691050();
  virtual void d11_00691050();
  virtual void d12_00691050();
  virtual void d13_00691050();
  virtual void d14_00691050();
  virtual void F3C(G133_00691050Obj_00691050 *p, int f);
};
struct G133_00691050Self_00691050 { void ChangeBudgetItemLine(G133_00691050Tgt_00691050 *t, unsigned idx, unsigned val); };
#pragma code_seg(".text$00691050")
void G133_00691050Self_00691050::ChangeBudgetItemLine(G133_00691050Tgt_00691050 *t, unsigned idx, unsigned val)
{
    G133_00691050Vec_00691050 v;
    G133_00691050Get_005ff510_00691050(t, 0xea54d284, &v);
    if (idx >= (unsigned)(v.e - v.b))
        return;
    v.b[idx] = val;
    void *m = G133_00691050Alloc_005fd840_00691050(0x1c);
    G133_00691050Obj_00691050 *o = m ? ((G133_00691050Obj_00691050 *)m)->Init_005fde50(0xea54d284) : 0;
    t->F3C(o, 0);
    G133_00691050Set_005fe6b0_00691050(t, 0xea54d284, &v);
}
#pragma code_seg()





