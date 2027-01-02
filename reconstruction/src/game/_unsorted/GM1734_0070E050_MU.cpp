#define D4_0070E050(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
struct G119_B_0070E050_0070E050 {
    virtual void a0_0070E050(); virtual void a1_0070E050(); virtual void a2();
    virtual int M0C();
    D4_0070E050(a) D4_0070E050(b) D4_0070E050(c) D4_0070E050(d) D4_0070E050(e) D4_0070E050(f) D4_0070E050(g) D4_0070E050(h) D4_0070E050(i) D4_0070E050(j) D4_0070E050(k) D4_0070E050(l) D4_0070E050(m) D4_0070E050(n) D4_0070E050(o) D4_0070E050(p) D4_0070E050(q) D4_0070E050(r) D4_0070E050(s) D4_0070E050(t) D4_0070E050(u) D4_0070E050(v) D4_0070E050(w) 
    virtual void e1_0070E050(); virtual void e2_0070E050(); virtual void e3_0070E050(); 
    virtual unsigned short *M18C();
    virtual void f1(); virtual void f2(); virtual void f3_0070E050();
    virtual unsigned *M19C();
};
struct G119_A_0070E050_0070E050 { virtual void a0_0070E050(); virtual void a1_0070E050(); virtual void a2(); virtual void a3_0070E050(); virtual void a4_0070E050();
    virtual G119_B_0070E050_0070E050 *M14(); };
struct G119_S_0070E050_0070E050 { virtual void a0_0070E050(); virtual void a1_0070E050(); virtual void a2(); virtual void a3_0070E050(); virtual void a4_0070E050(); virtual void a5_0070E050(); virtual void a6_0070E050(); virtual void a7_0070E050(); virtual void a8();
    virtual G119_A_0070E050_0070E050 *M24(unsigned id); };
struct G119_T_0070E050_0070E050 { unsigned GetTrafficArrived(G119_S_0070E050_0070E050 *s, int idx); };
#pragma code_seg(".text$0070E050")
unsigned G119_T_0070E050_0070E050::GetTrafficArrived(G119_S_0070E050_0070E050 *s, int idx)
{
    int i = idx + 8;
    G119_A_0070E050_0070E050 *a = s->M24(0x8a0b4100);
    if (!a) return 0;
    G119_B_0070E050_0070E050 *b = a->M14();
    if (b->M0C() == 0x8004) return b->M18C()[i];
    return b->M19C()[i];
}
#pragma code_seg()
