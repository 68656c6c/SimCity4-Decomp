#include "cRZTimer.h"
#include "SC4MessageIDs.h"
struct cSC4AnimationTickManager_00448010;
struct G120Q_00448010 {
    virtual void q0(); virtual void AddRef(); virtual void q2(); virtual void q3(); virtual void q4();
    virtual void Set(unsigned id);
    virtual void q6(); virtual void q7(); virtual void q8(); virtual void q9(); virtual void q10(); virtual void q11();
    virtual void X(cSC4AnimationTickManager_00448010 *t);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void z0(); virtual void z1(); virtual void z2(); virtual void z3();
    virtual void Y(cSC4AnimationTickManager_00448010 *t);
    G120Q_00448010 *Ctor_009134D6();
};
struct G120S_00448010 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void A(void *p); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void B(void *p); };
void *__cdecl G120_New_009133DA(unsigned);
G120S_00448010 *__cdecl G120_GetSrv_008793EC();
struct cSC4AnimationTickManager_00448010 {
    char unknown_0x00[0xc];
    char f0c[0x2c - 0xc];
    bool f2c;
    char unknown_0x2d[3];
    G120Q_00448010 *f30;
    char unknown_0x34[4];
    cRZTimer f38;
    char pad_0x39[0x84 - 0x39 - 0x17];
    int f84;
    char pad_0x88[0x8c - 0x88];
    char f8c;
    bool Init();
};
#pragma code_seg(".text$00448010")
bool cSC4AnimationTickManager_00448010::Init()
{
    if (!f2c) {
        f2c = true;
        f84 = 0;
        f8c = 0;
        f38.Restart();
        G120S_00448010 *s = G120_GetSrv_008793EC();
        s->A(f0c);
        s->B(f0c);
        if (!f30) {
            void *m = G120_New_009133DA(0x2c);
            f30 = m ? ((G120Q_00448010 *)m)->Ctor_009134D6() : 0;
            f30->AddRef();
            f30->Set(kSC4MessageAnimationTick);
            f30->X(this);
            f30->Y(this);
        }
    }
    return true;
}
#pragma code_seg()
