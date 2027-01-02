#include "SC4MessageIDs.h"
struct TDOcc;
struct TDObj3 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual bool Test(TDOcc*); };
struct cIGZMessage2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual TDObj3** Get15();
};
struct TDG10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Get10(); };
struct TDG18 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void Get18(TDObj3**); };
extern TDG10* DAT_00b43db8;
extern TDG18* DAT_00b43dc4;
struct TDPrim0 { virtual void p0(); };
struct TDPrim4 { virtual void p4(); };
struct TDMsgT { virtual bool DoMessage(cIGZMessage2*); };
struct TDOcc {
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
struct cSC4PropOccupant : TDPrim0, TDPrim4, TDMsgT, TDOcc { bool DoMessage(cIGZMessage2*); };
struct cSC4TextDecalOccupant : cSC4PropOccupant {
    bool DoMessage(cIGZMessage2*);
    void UpdateDecal();
    void UpdateOverlayManager();
};
#pragma code_seg(".text$005F8030")
bool cSC4TextDecalOccupant::DoMessage(cIGZMessage2* msg)
{
    switch (msg->GetType()) {
    case kSC4MessageViewZRChange3:
        UpdateDecal();
        break;
    case kSC4MessagePostCityInit: {
        UpdateOverlayManager();
        TDObj3* p = 0;
        DAT_00b43dc4->Get18(&p);
        if (p) {
            if (p->Test(this) && DAT_00b43db8->Get10()) o29(2);
            p->Release();
        }
        break;
    }
    case kSC4MessagePostViewFilterChange: {
        TDObj3** pp = msg->Get15();
        if ((*pp)->Test(this) && DAT_00b43db8->Get10()) {
            if (!o32(2)) o29(2);
        } else {
            if (o32(2)) o31(2);
        }
        break;
    }
    }
    return cSC4PropOccupant::DoMessage(msg);
}
#pragma code_seg()


