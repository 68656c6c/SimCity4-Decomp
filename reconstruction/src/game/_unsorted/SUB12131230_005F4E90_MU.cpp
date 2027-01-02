#include "cS3DVector3.h"
struct VB_005F4E90 { virtual void vb0_005F4E90(); };
struct Notif_005F4E90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void Notify(VB_005F4E90* p, int f); };
extern Notif_005F4E90* g_b43dd0_005F4E90;
struct B1_005F4E90 { virtual void b1_005F4E90(); int p1[2]; };
struct B2_005F4E90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetPosition(cS3DVector3* p);
        virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
        virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
        virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
        virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
        virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
        virtual void vfn_0x78(); virtual void vfn_0x7c();
        virtual bool Test(int f);
    char pad_0x4[0x64 - 4];
    void Translate_005F4E90(cS3DVector3* p);
};
struct Occ_005F4E90 : B1_005F4E90, B2_005F4E90, virtual VB_005F4E90 {
    char pad_0x74[0xb4 - 0x74]; unsigned char ba8; unsigned char ba9;
    char pad_0xb6[0xdc - 0xb6]; cS3DVector3 pos; char pad_0xe8[0x104 - 0xe8]; cS3DVector3 c[6];
    void SetPosition(cS3DVector3* p);
};
#pragma code_seg(".text$005F4E90")
void Occ_005F4E90::SetPosition(cS3DVector3* p) {
    cS3DVector3 np = *p; cS3DVector3 op = pos; cS3DVector3 d = np - op;
    c[0] += d; c[1] += d; c[2] += d; c[3] += d; c[4] += d; c[5] += d;
    pos = np;
    ba9 |= 1; ++ba8; Translate_005F4E90(p);
    if (Test(2)) g_b43dd0_005F4E90->Notify(this, 4);
}
#pragma code_seg()
