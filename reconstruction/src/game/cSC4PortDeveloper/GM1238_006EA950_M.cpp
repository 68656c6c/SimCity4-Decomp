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
extern IGZ* DAT_00b43cec; extern IGZ* DAT_00b43d14; extern IGZ* DAT_00b43d08; extern IGZ* DAT_00b43d64; extern IGZ* DAT_00b43ccc;
struct PortDev {
    void* vt; char m04[9]; bool m0d; char pad_0xe[0x1c - 0xe];
    IGZ* m1c; IGZ* m20; IGZ* m24; IGZ* m28; IGZ* m2c;
    void readTunableVars();
    bool Init();
};
#pragma code_seg(".text$006EA950")
bool PortDev::Init()
{
    if (!m0d) {
        m0d = true;
        readTunableVars();
        IReg *r = DAT_00b43d5c;
        r->Register(m04, 6, RZS("cSC4PortDeveloper"), 2);
        if (!m28) { m28 = DAT_00b43cec; m28->AddRef(); }
        if (!m20) { m20 = DAT_00b43d14; m20->AddRef(); }
        if (!m24) { m24 = DAT_00b43d08; m24->AddRef(); }
        if (!m2c) { m2c = DAT_00b43d64; m2c->AddRef(); }
        if (!m1c) {
            m1c = DAT_00b43ccc; m1c->AddRef();
            m1c->Reg(m04, 0xe8bda2e7);
            m1c->Reg(m04, kSC4MessagePostCityInit);
            m1c->Reg(m04, kSC4MessageInsertOccupant);
        }
    }
    return true;
}
#pragma code_seg()














