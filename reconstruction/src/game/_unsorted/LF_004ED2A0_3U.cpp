struct G_004ED2A0 {
    virtual void s0_004ED2A0(); virtual void s1(); virtual void s2();
    virtual void Set3(char id, unsigned a, int b);
    virtual unsigned Get(int id, int a);
};
struct G1_004ED2A0 {
    virtual void s0_004ED2A0(); virtual void s1(); virtual void s2(); virtual void vfn_0xc();
    virtual unsigned Get1(int id);
};
struct Dd_004ED2A0 {
    virtual void s0_004ED2A0(); virtual void s1(); virtual void s2();
    virtual void Set(int id, unsigned v);
};
struct X { int Calc(); };
extern float DAT_00a823a4, DAT_00b21a30, DAT_00a8d45c_004ED2A0;
struct T {
    char unknown_0x00[0x24]; X *x;
    void F(G_004ED2A0 *src, G_004ED2A0 *dst);
};
#pragma code_seg(".text$004ED2A0")
void T::F(G_004ED2A0 *src, G_004ED2A0 *dst)
{
    ((Dd_004ED2A0 *)dst)->Set(0x20, src->Get(0x20, 1));
    G_004ED2A0 * c_72;
    c_72 = dst;
    ((Dd_004ED2A0 *)c_72)->Set(0x21, src->Get(0x21, 1));
    ((Dd_004ED2A0 *)dst)->Set(0x22, src->Get(0x22, 1));
    G_004ED2A0 * c_20;
    c_20 = dst;
    ((Dd_004ED2A0 *)c_20)->Set(0x40, src->Get(0x40, 1));
    ((Dd_004ED2A0 *)dst)->Set(0x41, src->Get(0x41, 1));
    ((Dd_004ED2A0 *)dst)->Set(0x42, src->Get(0x42, 1));
    float s = (float)(((G1_004ED2A0 *)src)->Get1(0x38)) * DAT_00a823a4;
    float t;
    t = DAT_00b21a30 * s;
    dst->Set3(0x1e, (int)t, 1);
    dst->Set3(0x1f, (int)(16.0f * t), 1);
    int n1 = ((G1_004ED2A0 *)src)->Get1(0x15);
    long n2 = ((G1_004ED2A0 *)src)->Get1(0x14);
    int q = (n2 * n1) / 1024;
    unsigned r = (unsigned)((x ? x->Calc() : 0) * q) >> 10;
    src->Set3(0xc, r, 1);
    dst->Set3(0x15, r, 0);
}
#pragma code_seg()


