#include "gzcom.h"

class cSC4EffectsMgr_00602180 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
    virtual void Update() = 0; // slot 6, offset 0x18
};

extern cSC4EffectsMgr_00602180 *gEffectsMgr;

#pragma code_seg(".text$00602180")
void UpdateEffectsMgr_00602180()
{
    gEffectsMgr->Update();
}
#pragma code_seg()
