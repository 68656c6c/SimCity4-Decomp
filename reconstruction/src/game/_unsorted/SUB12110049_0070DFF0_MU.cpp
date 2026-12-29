#define D4_0070DFF0_0070DFF0(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
struct G119_B_0070DFF0_0070DFF0_0070DFF0 {
    virtual void a0_0070DFF0_0070DFF0(); virtual void a1_0070DFF0_0070DFF0(); virtual void a2();
    virtual int M0C();
    D4_0070DFF0_0070DFF0(a) D4_0070DFF0_0070DFF0(b) D4_0070DFF0_0070DFF0(c) D4_0070DFF0_0070DFF0(d) D4_0070DFF0_0070DFF0(e) D4_0070DFF0_0070DFF0(f) D4_0070DFF0_0070DFF0(g) D4_0070DFF0_0070DFF0(h) D4_0070DFF0_0070DFF0(i) D4_0070DFF0_0070DFF0(j) D4_0070DFF0_0070DFF0(k) D4_0070DFF0_0070DFF0(l) D4_0070DFF0_0070DFF0(m) D4_0070DFF0_0070DFF0(n) D4_0070DFF0_0070DFF0(o) D4_0070DFF0_0070DFF0(p) D4_0070DFF0_0070DFF0(q) D4_0070DFF0_0070DFF0(r) D4_0070DFF0_0070DFF0(s) D4_0070DFF0_0070DFF0(t) D4_0070DFF0_0070DFF0(u) D4_0070DFF0_0070DFF0(v) D4_0070DFF0_0070DFF0(w) 
    virtual void e1_0070DFF0_0070DFF0(); virtual void e2_0070DFF0_0070DFF0(); virtual void e3_0070DFF0_0070DFF0(); 
    virtual unsigned short *M18C();
    virtual void f1(); virtual void f2(); virtual void f3_0070DFF0_0070DFF0();
    virtual unsigned *M19C();
};
struct G119_A_0070DFF0_0070DFF0_0070DFF0 { virtual void a0_0070DFF0_0070DFF0(); virtual void a1_0070DFF0_0070DFF0(); virtual void a2(); virtual void a3_0070DFF0_0070DFF0(); virtual void a4_0070DFF0_0070DFF0();
    virtual G119_B_0070DFF0_0070DFF0_0070DFF0 *M14(); };
struct G119_S_0070DFF0_0070DFF0_0070DFF0 { virtual void a0_0070DFF0_0070DFF0(); virtual void a1_0070DFF0_0070DFF0(); virtual void a2(); virtual void a3_0070DFF0_0070DFF0(); virtual void a4_0070DFF0_0070DFF0(); virtual void a5_0070DFF0_0070DFF0(); virtual void a6_0070DFF0_0070DFF0(); virtual void a7_0070DFF0_0070DFF0(); virtual void a8();
    virtual G119_A_0070DFF0_0070DFF0_0070DFF0 *M24(unsigned id); };
struct G119_T_0070DFF0_0070DFF0_0070DFF0 { unsigned Get(G119_S_0070DFF0_0070DFF0_0070DFF0 *s, int idx); };
#pragma code_seg(".text$0070DFF0")
unsigned G119_T_0070DFF0_0070DFF0_0070DFF0::Get(G119_S_0070DFF0_0070DFF0_0070DFF0 *s, int idx)
{
    int i = idx + 4;
    G119_A_0070DFF0_0070DFF0_0070DFF0 *a = s->M24(0x8a0b4100);
    if (!a) return 0;
    G119_B_0070DFF0_0070DFF0_0070DFF0 *b = a->M14();
    if (b->M0C() == 0x8004) return b->M18C()[i];
    return b->M19C()[i];
}
#pragma code_seg()
// submitted: c1-a; model opus
