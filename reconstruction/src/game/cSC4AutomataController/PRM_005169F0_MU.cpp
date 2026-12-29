//@@block 005169F0
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_005169F0 { T v; W_prmw_005169F0() {} W_prmw_005169F0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005169F0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
struct G158O_005169F0_005169F0 {
  virtual void v0_005169F0();
  virtual void v1_005169F0();
  virtual void Release();
  virtual void v3();
  virtual void v4();
  virtual void v5_005169F0();
  virtual void v6_005169F0();
  virtual void v7_005169F0();
  virtual void v8_005169F0();
  virtual void v9_005169F0();
  virtual void v10_005169F0();
  virtual void v11_005169F0();
  virtual void v12_005169F0();
  virtual void M34(int);
};
struct cSC4AutomataController_005169F0 {
  virtual void v0_005169F0();
  virtual void v1_005169F0();
  virtual void v2_005169F0();
  virtual void v3();
  virtual void v4();
  virtual void v5_005169F0();
  virtual void v6_005169F0();
  virtual void v7_005169F0();
  virtual void v8_005169F0();
  virtual void v9_005169F0();
  virtual void v10_005169F0();
  virtual void v11_005169F0();
  virtual bool M30_005169F0(int);
  virtual void v13_005169F0();
  virtual void v14_005169F0();
  virtual void v15_005169F0();
  virtual void v16_005169F0();
  virtual void v17_005169F0();
  virtual void M48_005169F0(int);
  int padA;
  char on;
  char pad_0xad0[3];
  G158O_005169F0_005169F0 *p0c;
  int f10;
  char pad_0x14[0x44 - 0x14];
  struct N { N *next; N *prev; G158O_005169F0_005169F0 *v; } *h;
  W_prmw_005169F0<int> f48;
  G158O_005169F0_005169F0 *p4c;
  bool Shutdown();
  void Clear();
};
void __cdecl G158Free_0090CF63_005169F0(void *p);
__forceinline void cSC4AutomataController_005169F0::Clear()
{
    N *n = h->next;
    while (n != h) {
        N *x = n;
        n = n->next;
        G158Free_0090CF63_005169F0(x);
    }
    h->next = h;
    h->prev = h;
    f48 = 0;
}
#pragma code_seg(".text$005169F0")
bool cSC4AutomataController_005169F0::Shutdown()
{
    M48_005169F0(0);
    if (on)
    {
        on = 0;
        for (N *n = h->next; n != h; n = n->next)
        {
            G158O_005169F0_005169F0 *o;
            o = n->v;
            if (M30_005169F0(0x100))
            {
                o->M34(0);
            }
            o->Release();
        }
        Clear();
        if (p0c)
        {
            G158O_005169F0_005169F0 *t = p0c;
            p0c = 0;
            t->Release();
        }
        if (p4c)
        {
            G158O_005169F0_005169F0 *t = p4c;
            p4c = 0;
            t->Release();
        }
        f10 = 0;
    }
    return true;
}
#pragma code_seg()
