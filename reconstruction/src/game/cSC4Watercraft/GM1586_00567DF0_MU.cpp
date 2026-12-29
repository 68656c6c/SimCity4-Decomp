//@@block 00567DF0
#define D1_00567DF0(n) virtual void z##n();
#define D4_00567DF0(n) D1_00567DF0(n##a) D1_00567DF0(n##b) D1_00567DF0(n##c) D1_00567DF0(n##d)
#define D16_00567DF0(n) D4_00567DF0(n##a) D4_00567DF0(n##b) D4_00567DF0(n##c) D4_00567DF0(n##d)
#define D32_00567DF0(n) D16_00567DF0(n##x) D16_00567DF0(n##y)
struct GA_00567DF0 {
    D32_00567DF0(a) D32_00567DF0(b) D16_00567DF0(c) D4_00567DF0(e) D4_00567DF0(f) D4_00567DF0(g) D1_00567DF0(h) D1_00567DF0(i) D1_00567DF0(j)
    virtual void slot95(int, int, int *, int *);
    D1_00567DF0(k) D1_00567DF0(l) D1_00567DF0(m)
    virtual char slot99(int, int);
};
struct GB_00567DF0 {
    D16_00567DF0(a) D1_00567DF0(b) D1_00567DF0(c)
    virtual float slot18(int, int);
    D4_00567DF0(e) virtual void vkeepn0_5_0_00567DF0(); virtual void vkeepn0_5_1_00567DF0(); virtual void vkeepn0_5_2_00567DF0();         
             D1_00567DF0(x) D1_00567DF0(y) D1_00567DF0(z)
    virtual float slot29();
};
extern GA_00567DF0 *g_b43cec_00567DF0;
extern GB_00567DF0 *g_b43cf4_00567DF0;
struct WC_00567DF0 {
    char pad_0xad[0x2f4];
    int x;
    int pad2;
    int y;
    unsigned char OnLand();
};
#pragma code_seg(".text$00567DF0")
unsigned char WC_00567DF0::OnLand()
{
    int a, b;
    int * a_3 = &a;
    g_b43cec_00567DF0->slot95(x, y, a_3, &b);
    if (g_b43cec_00567DF0->slot99(a, b))
    {
        GB_00567DF0 * c_990 = g_b43cf4_00567DF0;
        float h = g_b43cf4_00567DF0->slot18(a, b);
        return c_990->slot29() < h;
    }
    return false;
}
#pragma code_seg()


