struct G5C_004405F0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9();
    virtual void M28(); };
struct YV_004405F0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28();
    virtual void M74(unsigned char v);   // +0x74
    virtual bool M78();             // +0x78
};
struct GEC_004405F0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
    virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void vfn_0xc0();
    virtual YV_004405F0 *MC4();              // +0xc4
};
extern G5C_004405F0 *DAT_00b43d5c_004405F0;
extern GEC_004405F0 *DAT_00b43cec_004405F0;
struct TT895_004405F0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16();
    virtual void M44_004405F0(int a, int b, int c, int d);   // +0x44
    virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
    virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25();
    virtual void M68_004405F0(void *p);                      // +0x68
    char pad_0x4[0x9c - 4];
    bool f9c;
    int fa0;
    char fa4[0x10];
    int fb4, fb8, fbc, fc0;
    unsigned char fc4;
    bool fc5;
    int fc8, fcc;
    void Jump_004405F0(int x, int z);                        // 0x4402B0
    bool ExecuteTask();
};
#pragma code_seg(".text$004405F0")
bool TT895_004405F0::ExecuteTask()
{
    if (!f9c) {
    if (fa0 == 0)
        return false;
    if (fc8 == 0 && fcc == 0) {
        fc8 = (fbc + fb4) / 2;
        fcc = (fc0 + fb8) / 2;
    }
    if (fc8 != 0 && fcc != 0)
        Jump_004405F0(fc8, fcc);
    switch (fa0) {
    case 5:
        if (DAT_00b43d5c_004405F0)
            DAT_00b43d5c_004405F0->M28();
        M44_004405F0(fb4, fb8, fbc, fc0);
        break;
    case 9:
        M68_004405F0(fa4);
    case 1:
    case 2:
    case 3:
    case 8:
    case 17:
        M44_004405F0(fb4, fb8, fbc, fc0);
        break;
    }
    YV_004405F0 *v = DAT_00b43cec_004405F0->MC4();
    if (v) {
        fc5 = v->M78();
        v->M74(fc4);
    }
    f9c = true;
    }
    return true;
}
#pragma code_seg()
