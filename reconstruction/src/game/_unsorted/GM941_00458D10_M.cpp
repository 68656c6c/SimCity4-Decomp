#include "SC4MessageIDs.h"
struct G230I_X;
struct G230I_O {
    virtual void vfn_0x00();
    virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void M14(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void M30(G230I_X* x);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void M40(int v);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void M54(unsigned v);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void M68(unsigned v);
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void M84(G230I_X* x);
};
struct G230I_Disp { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void M10(G230I_O* o, int f); };
struct G230I_X {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned GetV();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool Q80(int v);
    virtual void Post(unsigned id, unsigned x);
};
struct G230I_B { virtual void b0(); };
struct G230I_D : G230I_B, G230I_X { void Post(unsigned id, unsigned x); };
struct G230I_M { G230I_O* Ctor_009134D6(); };
void* G230I_New_009133DA(unsigned n);
extern G230I_Disp* DAT_00b23194;
extern G230I_Disp* DAT_00b43ccc;
#pragma code_seg(".text$00458D10")
void G230I_D::Post(unsigned id, unsigned x)
{
    G230I_X::Post(id, x);
    if (id == kSC4MessageInsertOccupant || id == kSC4MessageRemoveOccupant) {
        if (DAT_00b23194 == 0)
            DAT_00b23194 = DAT_00b43ccc;
        void* m = G230I_New_009133DA(0x2c);
        G230I_O* o = m ? ((G230I_M*)m)->Ctor_009134D6() : 0;
        if (o) o->AddRef();
        o->M14(id == kSC4MessageInsertOccupant ? kSC4MessageInsertBuildingOccupant : kSC4MessageRemoveBuildingOccupant);
        o->M30(this);
        o->M84(this);
        o->M40(Q80(4));
        o->M54(GetV());
        o->M68(x);
        DAT_00b23194->M10(o, 0);
        o->Release();
    }
}
#pragma code_seg()







