struct G96C_530_005FD530 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual bool M(int a); };
struct G96H_530_005FD530 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual G96C_530_005FD530 *GetC(); };
struct G96A_530_005FD530 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual G96H_530_005FD530 *GetH(int id); };

#pragma code_seg(".text$005FD530")
bool G96F_530(G96A_530_005FD530 *o,int id,int v)
{
    bool r = false;
    G96H_530_005FD530 *h = o->GetH(id);
    if (h) r = h->GetC()->M(v);
    return r;
}
#pragma code_seg()
