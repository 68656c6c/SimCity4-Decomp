struct G96C_3C0_005FD3C0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual bool M(int a); };
struct G96H_3C0_005FD3C0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual G96C_3C0_005FD3C0 *GetC(); };
struct G96A_3C0_005FD3C0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual G96H_3C0_005FD3C0 *GetH(int id); };

#pragma code_seg(".text$005FD3C0")
bool G96F_3C0(G96A_3C0_005FD3C0 *o,int id,int v)
{
    bool r = false;
    G96H_3C0_005FD3C0 *h = o->GetH(id);
    if (h) r = h->GetC()->M(v);
    return r;
}
#pragma code_seg()
