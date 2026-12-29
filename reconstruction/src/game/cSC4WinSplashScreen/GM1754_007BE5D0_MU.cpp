//@@block 007BE5D0
struct G153Ref_007BE5D0_007BE5D0 {
    virtual int QI(unsigned id, void *out);
    virtual void AddRef();
    virtual void Release();
};
struct G153P_007BE5D0_007BE5D0 {
    virtual void a0_007BE5D0();
    virtual void a1_007BE5D0();
    virtual void a2();
    virtual void a3_007BE5D0();
    virtual void a4_007BE5D0();
    virtual void a5_007BE5D0();
    virtual void a6_007BE5D0();
    virtual void a7_007BE5D0();
    virtual void a8();
    virtual void a9_007BE5D0();
    virtual void aa_007BE5D0();
    virtual void ab_007BE5D0();
    virtual void ac_007BE5D0();
    virtual void ad_007BE5D0();
    virtual void ae_007BE5D0();
    virtual void af_007BE5D0();
    virtual void a10_007BE5D0();
    virtual void a11_007BE5D0();
    virtual void a12_007BE5D0();
    virtual void a13_007BE5D0();
    virtual void a14_007BE5D0();
    virtual void a15_007BE5D0();
    virtual void a16_007BE5D0();
    virtual void a17_007BE5D0();
    virtual void a18_007BE5D0();
    virtual void a19_007BE5D0();
    virtual void a1a_007BE5D0();
    virtual void a1b_007BE5D0();
    virtual void a1c_007BE5D0();
    virtual void a1d_007BE5D0();
    virtual void a1e_007BE5D0();
    virtual void a1f_007BE5D0();
    virtual void a20_007BE5D0();
    virtual void a21_007BE5D0();
    virtual void a22_007BE5D0();
    virtual void a23_007BE5D0();
    virtual void a24_007BE5D0();
    virtual void a25_007BE5D0();
    virtual void a26_007BE5D0();
    virtual void a27_007BE5D0();
    virtual void a28_007BE5D0();
    virtual int A4();
    virtual int A8();
};
struct G153Em_007BE5D0_007BE5D0 {
    virtual void a0_007BE5D0();
    virtual void a1_007BE5D0();
    virtual void a2();
    virtual void a3_007BE5D0();
    virtual void a4_007BE5D0();
    virtual void a5_007BE5D0();
    virtual void a6_007BE5D0();
    virtual void a7_007BE5D0();
    virtual void a8();
    virtual void Reg(void (*cb)(), void *who);
};
extern G153Ref_007BE5D0_007BE5D0 *DAT_00b43c9c_007BE5D0;
void G153Cb_007BE480_007BE5D0();
struct G153_007BE5D0_007BE5D0;
struct G153_007BE5D0_007BE5D0 {
    virtual void a0_007BE5D0();
    virtual void a1_007BE5D0();
    virtual void a2();
    virtual void a3_007BE5D0();
    virtual void a4_007BE5D0();
    virtual void a5_007BE5D0();
    virtual void a6_007BE5D0();
    virtual void a7_007BE5D0();
    virtual void a8();
    virtual void a9_007BE5D0();
    virtual G153P_007BE5D0_007BE5D0 *Get28_007BE5D0();
    virtual void ab_007BE5D0();
    virtual void ac_007BE5D0();
    virtual void ad_007BE5D0();
    virtual void ae_007BE5D0();
    virtual void af_007BE5D0();
    virtual void a10_007BE5D0();
    virtual void a11_007BE5D0();
    virtual void a12_007BE5D0();
    virtual void a13_007BE5D0();
    virtual void a14_007BE5D0();
    virtual void a15_007BE5D0();
    virtual void a16_007BE5D0();
    virtual void a17_007BE5D0();
    virtual void a18_007BE5D0();
    virtual void a19_007BE5D0();
    virtual void a1a_007BE5D0();
    virtual void a1b_007BE5D0();
    virtual void a1c_007BE5D0();
    virtual void a1d_007BE5D0();
    virtual void a1e_007BE5D0();
    virtual void a1f_007BE5D0();
    virtual void a20_007BE5D0();
    virtual void a21_007BE5D0();
    virtual void a22_007BE5D0();
    virtual void a23_007BE5D0();
    virtual void a24_007BE5D0();
    virtual void a25_007BE5D0();
    virtual void a26_007BE5D0();
    virtual void a27_007BE5D0();
    virtual void a28_007BE5D0();
    virtual void a29_007BE5D0();
    virtual void a2a_007BE5D0();
    virtual void a2b_007BE5D0();
    virtual void a2c_007BE5D0();
    virtual void a2d_007BE5D0();
    virtual void a2e_007BE5D0();
    virtual void a2f_007BE5D0();
    virtual void a30_007BE5D0();
    virtual void a31_007BE5D0();
    virtual void a32_007BE5D0();
    virtual void a33_007BE5D0();
    virtual void a34_007BE5D0();
    virtual void a35_007BE5D0();
    virtual void a36_007BE5D0();
    virtual void V37_007BE5D0(int a, int b, int c, int d);
    char pad_0x4[0xe0 - 4];
    G153Ref_007BE5D0_007BE5D0 *fe0;
    G153Ref_007BE5D0_007BE5D0 *fe4;
    G153Em_007BE5D0_007BE5D0 fe8;
    bool F0099bc31_007BE5D0();
    void F0099c2c3_007BE5D0();
    void F007be210_007BE5D0();
    bool Init();
};
inline void Assign_007BE5D0_007BE5D0(G153Ref_007BE5D0_007BE5D0 *&dst, G153Ref_007BE5D0_007BE5D0 *n)
{
    G153Ref_007BE5D0_007BE5D0 *old = dst;
    if (n != old) {
        if (n)
            n->AddRef();
        dst = n;
        if (old)
            old->Release();
    }
}
#pragma code_seg(".text$007BE5D0")
bool G153_007BE5D0_007BE5D0::Init()
{
    if (!F0099bc31_007BE5D0())
    {
        F0099c2c3_007BE5D0();
        V37_007BE5D0(0, 0, Get28_007BE5D0()->A4(), Get28_007BE5D0()->A8());
        F007be210_007BE5D0();
        Assign_007BE5D0_007BE5D0(fe0, DAT_00b43c9c_007BE5D0);
        G153Ref_007BE5D0_007BE5D0 *r4 = fe4;
        G153Ref_007BE5D0_007BE5D0 *r0 = fe0;
        if (r4)
        {
            fe4 = 0;
            r4->Release();
        }
        r0->QI(0xc47b747c, &fe4);
        fe8.Reg(G153Cb_007BE480_007BE5D0, this);
    }
    return true;
}
#pragma code_seg()


