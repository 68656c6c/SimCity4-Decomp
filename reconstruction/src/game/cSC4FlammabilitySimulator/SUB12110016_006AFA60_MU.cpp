#include "SC4MessageIDs.h"
#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#endif
struct A8W_006AFA60 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Is(unsigned id); };
struct A8X_006AFA60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual A8W_006AFA60* Kind(); };
struct A8Z_006AFA60 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual A8X_006AFA60* Occ(); };
struct A8Y_006AFA60 { V1 V1 virtual void Release(); V16 V16 V4 V4 V4 V1 virtual A8Z_006AFA60* Get(); };
struct A8V_006AFA60 { virtual bool QI(unsigned iid, void** out); };
struct A8M_006AFA60 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int Data(); virtual A8X_006AFA60* Obj();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual A8V_006AFA60* Src(); };
struct A8W2_006AFA60 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Is(unsigned id); };
struct A8X2_006AFA60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual A8W2_006AFA60* Kind(); };
struct A8Sim_006AFA60 { void DoDaily(int d); void DoOccupantUpdate(A8X_006AFA60* o, bool add); void DoOccupantUpdate(A8X2_006AFA60* o, bool add); float ComputeGlobalMultiplier(); };
struct A8Msg_006AFA60 {
    void* vt; char pad_0x4[0x60 - 4]; float f60;
    __forceinline A8Sim_006AFA60* Sim_006AFA60() { return (A8Sim_006AFA60*)((char*)this - 4); }
    bool DoMessage(A8M_006AFA60* m);
};
#pragma code_seg(".text$006AFA60")
bool A8Msg_006AFA60::DoMessage(A8M_006AFA60* m)
{
    switch (m->Type()) {
    case kSC4MessageSimNewDay:
        Sim_006AFA60()->DoDaily(m->Data());
        return true;
    case kSC4MessageInsertOccupant: {
        A8X_006AFA60* o = m->Obj();
        if (!o->Kind()->Is(0x29244db)) Sim_006AFA60()->DoOccupantUpdate(o, true);
        return true;
    }
    case kSC4MessageRemoveOccupant: {
        A8X_006AFA60* o = m->Obj();
        if (!o->Kind()->Is(0x29244db)) Sim_006AFA60()->DoOccupantUpdate(o, false);
        return true;
    }
    case 0xe99b3d4d: {
        A8V_006AFA60* v = m->Src();
        A8Y_006AFA60* y = 0;
        if (v && v->QI(0xe818fced, (void**)&y)) {
            A8Z_006AFA60* z = y->Get();
            if (z) Sim_006AFA60()->DoOccupantUpdate(z->Occ(), false);
            y->Release();
        }
        return true;
    }
    case kSC4MessageSeasonChange:
    case kSC4MessageOrdinanceUpdated:
        f60 = Sim_006AFA60()->ComputeGlobalMultiplier();
        return true;
    case kSC4MessageChangeOccupant: {
        A8X_006AFA60* o = m->Obj();
        if (!o->Kind()->Is(0x29244db)) Sim_006AFA60()->DoOccupantUpdate(o, true);
        return true;
    }
    case 0x66956810:
        return true;
        break;
    }
    return true;
}
#pragma code_seg()
