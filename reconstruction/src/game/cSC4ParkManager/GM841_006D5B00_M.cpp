#include "SC4MessageIDs.h"
struct IR { virtual void a0(); virtual void AddRef(); virtual void Release(); };
struct IA : IR { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void S5(void *, unsigned); };
struct IC : IR { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void S5(unsigned, unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void S13(void *); };
struct IB : IR {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual IC *S25(unsigned, unsigned); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual IC *S28(unsigned); };
struct RZS { void *vt; char *p; int x[3]; RZS *init(const char *, int); };
struct ID : IR {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void S19(void *, int, RZS *); };
extern IR *DAT_00b43cec;
extern IB *DAT_00b43d64;
extern IR *DAT_00b43d08;
extern IA *DAT_00b43ccc;
extern ID *DAT_00b43d5c;
extern char DAT_00b0d3cc[];
extern char DAT_00a80810[];
void RZSTLFree(void *block);
struct Park {
    void *vt; char f4[8]; char b0c; char pad_0xd[7]; char b14; char pad_0x15[0x20 - 0x15];
    IR *p20; IB *p24; IA *p28; IC *p2c; IR *p30;
    void ReadTuningParams();
    char Init();
};
#pragma code_seg(".text$006D5B00")
char Park::Init() {
    if (!b0c) {
        b0c = 1;
        if (!b14) { ReadTuningParams(); b14 = 1; }
        if (!p20) { p20 = DAT_00b43cec; p20->AddRef(); }
        if (!p24) { p24 = (IB *)DAT_00b43d64; p24->AddRef(); }
        p2c = p24->S28(0x8a4260a6);
        if (!p2c) {
            p2c = p24->S25(0x8a4260a6, 0x6a357b96);
            p2c->S5(0x6a3ff01c, 0xca49375e);
            p2c->S13(DAT_00b0d3cc);
        }
        p2c->AddRef();
        if (!p30) { p30 = DAT_00b43d08; p30->AddRef(); }
        if (!p28) {
            p28 = DAT_00b43ccc; p28->AddRef();
            p28->S5(f4, kSC4MessageInsertOccupant);
            p28->S5(f4, kSC4MessageRemoveOccupant);
        }
        ID *d = DAT_00b43d5c;
        d->AddRef();
        RZS s;
        d->S19(f4, 6, s.init("cSC4ParkManager", 2));
        s.vt = DAT_00a80810;
        if (s.p) RZSTLFree(s.p);
        d->Release();
    }
    return 1;
}
#pragma code_seg()



