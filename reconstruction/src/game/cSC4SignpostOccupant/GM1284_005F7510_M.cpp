#include "SC4MessageIDs.h"
struct SPOcc;
struct SPObj3 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Test(SPOcc*); };
struct SPMsg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual unsigned Get14();
    virtual SPObj3** Get15();
};
struct SPG10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Get10(); };
extern SPG10* DAT_00b43db8;
struct SPPrim0 { virtual void p0(); };
struct SPPrim4 { virtual void p4(); };
struct SPMsgT { virtual bool DoMessage(SPMsg*); };
struct SPOcc {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual bool o29(int);
    virtual void vfn_0x78();
    virtual bool o31(int);
    virtual bool o32(int);
};
struct cSC4PropOccupant_5F7 : SPPrim0, SPPrim4, SPMsgT, SPOcc { bool DoMessage(SPMsg*); };
struct cSC4SignpostOccupant : cSC4PropOccupant_5F7 {
    bool DoMessage(SPMsg*);
    void RebuildModel();
    void AdvanceCaretTimer(unsigned);
};
#pragma code_seg(".text$005F7510")
bool cSC4SignpostOccupant::DoMessage(SPMsg* msg)
{
    switch (msg->GetType()) {
    case kSC4MessageViewZRChange3:
        RebuildModel();
        break;
    case kSC4MessageAnimationTick:
        AdvanceCaretTimer(msg->Get14() / 1000);
        break;
    case kSC4MessagePostViewFilterChange: {
        SPObj3** pp = msg->Get15();
        if ((*pp)->Test(this) && DAT_00b43db8->Get10()) {
            if (!o32(2)) o29(2);
        } else {
            if (o32(2)) o31(2);
        }
        break;
    }
    }
    return cSC4PropOccupant_5F7::DoMessage(msg);
}
#pragma code_seg()




