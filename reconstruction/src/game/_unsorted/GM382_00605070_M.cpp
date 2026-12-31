struct W_00605070 { virtual void F0(); virtual void F1(); virtual void F2(int a); virtual int F3(); virtual void vfn_0x10(); virtual void F5(); virtual void F6(int a); };
struct Sub_00605070 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void GetPt(float *p); };
struct T_00605070 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void d();
    virtual float G(float x, float z);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual float H(float x, float z); };
extern T_00605070 *DAT_00b43cf4;
struct S_00605070 {
    int p0;
    Sub_00605070 s4;
    char pad_0x8[0x1d0 - 8];
    W_00605070 w;
    void F(int arg);
};
#pragma code_seg(".text$00605070")
void S_00605070::F(int arg)
{
    if (w.F3()) w.F1();
    w.F2(arg);
    if (arg) {
        w.F0();
        float pt[3];
        s4.GetPt(pt);
        T_00605070 *t = DAT_00b43cf4;
        if (t) {
            float a = t->H(pt[0], pt[2]);
            float b = t->G(pt[0], pt[2]);
            if (a - b > 12.0f) {
                w.F6(0);
                w.F5();
            }
        }
    }
}
#pragma code_seg()

