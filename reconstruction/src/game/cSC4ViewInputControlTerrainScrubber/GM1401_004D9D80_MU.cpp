//@@block 004D9D80
struct G196V3_004D9D80_004D9D80 { float a, b, c; G196V3_004D9D80_004D9D80(const float& x, const float& y, const float& z) : a(x), b(y), c(z) {} };
struct G196V2_004D9D80_004D9D80 { float a, b; };
struct G196I_004D9D80_004D9D80 { virtual void a0_004D9D80(); virtual void a1_004D9D80(); virtual void a2(); virtual void a3_004D9D80(); virtual void a4_004D9D80(); virtual void a5_004D9D80(); virtual void a6_004D9D80(); virtual void a7_004D9D80(); virtual void a8(); virtual void a9_004D9D80(); virtual void a10_004D9D80(); virtual void a11_004D9D80(); virtual void a12_004D9D80(); virtual void a13_004D9D80(); virtual void a14_004D9D80(); virtual void a15_004D9D80(); virtual void a16_004D9D80(); virtual void a17_004D9D80(); virtual void a18_004D9D80(); virtual void V4c(); };
extern float DAT_00b21928_004D9D80;
struct G196M_004D9D80_004D9D80 {
    char pad_0xad[0x64]; bool f64; bool f65; char pad_u1[2]; G196V2_004D9D80_004D9D80 pos; G196I_004D9D80_004D9D80 *o; char pad_0x74[0xac-0x74]; bool fac;
    bool F4d8d10_004D9D80(int x, int y, G196V3_004D9D80_004D9D80 *v);
    void F4d9160_004D9D80(G196V3_004D9D80_004D9D80 *v, int a);
    bool F4d9a30_004D9D80(G196V2_004D9D80_004D9D80 *dst, G196V2_004D9D80_004D9D80 *src);
    void F4d9740_004D9D80(int a);
    bool OnMouseMove(int x, int y, int z);
};
#pragma code_seg(".text$004D9D80")
bool G196M_004D9D80_004D9D80::OnMouseMove(int x, int y, int z)
{
    G196V3_004D9D80_004D9D80 v(DAT_00b21928_004D9D80, DAT_00b21928_004D9D80, DAT_00b21928_004D9D80);
    f65 = f64;
    if (!fac)
    {
        if (!F4d8d10_004D9D80(x, y, &v) && !f64)
        {
            F4d9160_004D9D80(&v, 0);
            return true;
        }
        G196V2_004D9D80_004D9D80 q;
        q.a = v.a;
        q.b = v.c;
        if (f64)
        {
            F4d9a30_004D9D80(&pos, &q);
            F4d9740_004D9D80(0);
            pos = q;
            if (o)
            {
                o->V4c();
            }
            fac = true;
        }
        F4d9160_004D9D80(&v, 1);
    }
    return true;
}
#pragma code_seg()




