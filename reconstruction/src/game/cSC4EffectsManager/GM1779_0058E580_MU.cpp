#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Spd_0058E580 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual float f32(); };
struct Win { V16 V16 V1 virtual void f33(int*,int*); };
struct WinPtr_0058E580 { Win* p; WinPtr_0058E580() : p(0) {} ~WinPtr_0058E580(); Win* operator->() const { return p; } };
struct Fac_0058E580 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void f5(unsigned,int,WinPtr_0058E580*); };
Fac_0058E580* __cdecl FUN_008793ec_0058E580();
struct Vp_0058E580 { char FUN_007f9080(int,int,cS3DVector3*,cS3DVector3*); };
extern Spd_0058E580* DAT_00b43d5c_0058E580;
extern Vp_0058E580* DAT_00b43dd8_0058E580;
extern float DAT_00b22c5c_0058E580;
struct Sub_0058E580 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void f4(float); };
struct Eff_0058E580 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char f5();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void f11(int,cS3DVector3*,int);
    Sub_0058E580 s;
    char pad_u1[0x20];
    unsigned b0 : 5;
    unsigned b5 : 1;
    bool B5() const { return b5; }
};
#include <vector>
struct EfMgr_0058E580 {
    char pad_u2[0x1b8];
    unsigned ticks;
    float time;
    char pad_0x1c0[0xb94 - 0x1c0];
    std::vector<Eff_0058E580*> arr;
    char pad_0xba0[0xbac - 0xba0];
    std::vector<int> list;
    void DoAnimationTick(unsigned);
};
#pragma code_seg(".text$0058E580")
void EfMgr_0058E580::DoAnimationTick(unsigned dt)
{
    if (DAT_00b43d5c_0058E580)
        dt = (unsigned)(DAT_00b43d5c_0058E580->f32() * (float)dt);
    ticks += dt;
    time = (float)((double)ticks * 1e-06);
    WinPtr_0058E580 win;
    Fac_0058E580* f = FUN_008793ec_0058E580();
    if (f)
        f->f5(0xa417445e, 0x5a4, &win);
    cS3DVector3 A(DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580);
    cS3DVector3 B(DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580);
    int x, y;
    win->f33(&x, &y);
    DAT_00b43dd8_0058E580->FUN_007f9080(x, y, &A, &B);
    for (unsigned i = 0; i < list.size(); i++)
    {
        int idx = list[i];
        if (arr[idx]->f5())
        {
            if (arr[idx]->B5())
                arr[idx]->f11(9, &A, 2);
            arr[idx]->s.f4((float)((double)dt * 1e-06));
        }
    }
}
#pragma code_seg()
