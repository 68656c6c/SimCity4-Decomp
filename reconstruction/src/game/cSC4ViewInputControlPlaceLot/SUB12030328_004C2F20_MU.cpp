#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Msg818_004C2F20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Id(); };
struct Sim818_004C2F20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual char Paused(); };
struct Sys818_004C2F20 { V64 V1 V1 virtual Sim818_004C2F20* Sim(); };
struct Eff818_004C2F20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void Stop(int); virtual char Active(); };
struct Lg818_004C2F20 { void FUN_005fb2d0(bool); };
struct Rng818_004C2F20 { void FUN_007d20e0(); };
struct Sel818_004C2F20 { V16 V16 V16 V1 virtual Rng818_004C2F20* R(); };
struct B818_004C2F20 { char unknown_0x00[0x1c]; Sel818_004C2F20* sel; void FUN_004be0a0(); void FUN_004c2660(unsigned char, unsigned char, void*); };
extern Sys818_004C2F20* DAT_00b43cf4_004C2F20;
struct Pl818_004C2F20 {
    char unknown_0x00[0x60];
    char f60[0xc];
    unsigned char f6c, f6d;
    char pad_0x6e[0x84 - 0x6e];
    Lg818_004C2F20 lg;
    char pad_0x85[0xb4 - 0x85];
    Eff818_004C2F20* e1;
    Eff818_004C2F20* e2;
    char pad_0xbc[0xf0 - 0xbc];
    char ff0;
    char Do(Msg818_004C2F20* m);
    B818_004C2F20* Outer_004C2F20() { return (B818_004C2F20*)((char*)this - 0x28); }
};
#pragma code_seg(".text$004C2F20")
char Pl818_004C2F20::Do(Msg818_004C2F20* m)
{
    switch (m->Id())
    {
        case 0x49d5b83f:
        Outer_004C2F20()->FUN_004be0a0();
        return 0;
        case kSC4MessageToggleTerrainGridDisplay:
        lg.FUN_005fb2d0(!DAT_00b43cf4_004C2F20->Sim()->Paused());
        return 0;
        case kSC4MessageInsertOccupant:
        case kSC4MessageRemoveOccupant:
        if (!ff0)
        {
            B818_004C2F20* b = Outer_004C2F20();
            if (b->sel)
            {
                b->sel->R()->FUN_007d20e0();
                return 0;
            }
        }
        break;
        case kSC4MessageViewZRChange3:
        case 0xc9f775bb:
        if (e1 && e1->Active())
        {
            e1->Stop(0);
        }
        if (e1)
        {
            Eff818_004C2F20* p = e1;
            e1 = 0;
            p->Release();
        }
        if (e2 && e2->Active())
        {
            e2->Stop(0);
        }
        if (e2)
        {
            Eff818_004C2F20* p = e2;
            e2 = 0;
            p->Release();
        }
        Outer_004C2F20()->FUN_004c2660(f6c, f6d, f60);
        break;
    }
    return 0;
}
#pragma code_seg()
