extern const float DAT_00ab44d0;
extern float DAT_00b0d7a4;
__forceinline int FloorI_G(float v)
{
    float t = (v - 0.5f) + DAT_00ab44d0;
    int i = *(int*)&t - 0x4b400000;
    int j = i + 1;
    if (v == (float)j) i = j;
    return i;
}
struct R4_G { int a, b, c, d; };
struct Ter_G { void F740f10(R4_G* out, int x, int y, int r); };
struct Disp_G {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char Add(void* o, int a, int b); };
struct ATM_G {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char Reg(void* p, int f); };
ATM_G* FUN_00602600();
extern Disp_G* DAT_00b43dd0;
struct Lava_G {
    char unknown_0x00[0xc]; int mc; char m10; char m11; char m12; char m13; Ter_G* ter; int m18; float m1c; char unknown_0x20[0x2c];
    R4_G r4c; R4_G r5c; char unknown_0x6c[0x24]; int m90;
    void F75f3d0(int x, int y);
    void F(float x, float y, float r, char f);
};
#pragma code_seg(".text$0075F8C0")
void Lava_G::F(float x, float y, float r, char f)
{
    int ix = FloorI_G(DAT_00b0d7a4 * x);
    int iy = FloorI_G(DAT_00b0d7a4 * y);
    ter->F740f10(&r4c, ix, iy, (int)(r / m1c));
    r5c = r4c;
    m90 = 0;
    F75f3d0(ix, iy);
    if (DAT_00b43dd0 && !m12) m12 = DAT_00b43dd0->Add(this, 5, 1000);
    if (f && !m11) {
        ATM_G* a = FUN_00602600();
        if (a) m11 = a->Reg(&mc, 0xc0);
    }
}
#pragma code_seg()




