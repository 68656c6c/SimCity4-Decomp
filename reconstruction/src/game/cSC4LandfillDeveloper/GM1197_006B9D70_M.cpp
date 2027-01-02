#include "SC4MessageIDs.h"
typedef unsigned int uint;
extern char PTR_FUN_00a80810[];
void RZSTLFree(void *block);
struct RZS {
    void* vt; char *b, *e, *c; int x;
    RZS(const char*);
    __forceinline ~RZS() { vt = PTR_FUN_00a80810; if (b) RZSTLFree(b); }
};
struct IGZ { virtual int QI(int, int); virtual int AddRef(); virtual int Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Reg(void*, uint); };
struct IReg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void Register(void*, int, const RZS&, int); };
extern IReg* DAT_00b43d5c;
extern IGZ* DAT_00b43cec; extern IGZ* DAT_00b43cf4; extern IGZ* DAT_00b43d9c; extern IGZ* DAT_00b43d64; extern IGZ* DAT_00b43ccc;
struct LandfillDev {
    void* vt; char m04[8]; bool m0c; char pad_0xd[0x18 - 0xd];
    IGZ* m18; IGZ* m1c; IGZ* m20; IGZ* m24; IGZ* m28; char pad_0x2c[0x48 - 0x2c]; bool m48;
    void ReadTuningParams();
    bool Init();
};
#pragma code_seg(".text$006B9D70")
bool LandfillDev::Init()
{
    if (!m0c) {
        m0c = true;
        if (!m48) {
            ReadTuningParams();
            m48 = true;
        }
        IReg* reg = DAT_00b43d5c;
        reg->Register(m04, 6, RZS("cSC4LandfillDeveloper"), 2);
        if (!m1c) { m1c = DAT_00b43cec; m1c->AddRef(); }
        if (!m24) { m24 = DAT_00b43cf4; m24->AddRef(); }
        if (!m20) { m20 = DAT_00b43d9c; m20->AddRef(); }
        if (!m28) { m28 = DAT_00b43d64; m28->AddRef(); }
        if (!m18) {
            m18 = DAT_00b43ccc; m18->AddRef();
            m18->Reg(m04, kSC4MessageZoningChange);
            m18->Reg(m04, kSC4MessagePostCityInit);
            m18->Reg(m04, kSC4MessageFundsChanged);
            m18->Reg(m04, kSC4MessageTerrainHeightsChanged);
            m18->Reg(m04, kSC4MessagePreViewLevelChange);
        }
    }
    return true;
}
#pragma code_seg()









