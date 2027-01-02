#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
struct S4 { uint a; uint b; uint c; uint d; };
struct AMsg { uint a; uint b; };
struct Ctl { V1 V1 V1 virtual void f3(S4*); V64 V1 virtual void f69(); virtual void f70(); };
struct Graphs { char FUN_0076b6a0(); void FUN_0076e470(); void FUN_0076e420(); void FUN_0076e4b0(uint); };
struct BSel { char FUN_007696c0(); void FUN_007696b0(); };
struct Obj { virtual void vfn_0x00(); virtual void add(); virtual void rel(); };
struct Z { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Obj* f3(); };
struct Adv {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f6(); virtual void f7(); virtual void vfn_0x20(); virtual char f9(); char _4[0xc]; Z* m10; };
struct Loc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void rel(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void f5(int, int); };
struct W18c { V16 V16 V4 V1 virtual void f37(uint, uint, Loc**); };
struct SubW { V64 V64 V16 V1 V1 V1 virtual void f147(Obj*, S4*); };
struct Tb {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void f26(); virtual char f27(); };
struct City { V64 V16 V1 virtual Tb* f81(); };
extern City* DAT_00b43cec;
struct View {
    char _0[0xc]; SubW sub; char _10[0x17c]; W18c* m18c; char _190[0x158]; Adv* m2e8;
    char _2ec[0xc]; Graphs* m2f8; BSel* m2fc; Ctl* m300; char _304[8]; Ctl* m30c;
    char _310[0x60]; int m370; int m374;
    void HandleAdviceLinkMessage(AMsg* msg);
    __forceinline void CloseTb() {
        if (DAT_00b43cec->f81()->f27())
            DAT_00b43cec->f81()->f26();
    }
    __forceinline void CloseTail() {
        if (m30c)
            m30c->f70();
        if (m2fc && m2fc->FUN_007696c0())
            m2fc->FUN_007696b0();
    }
    __forceinline void HideAdvA() {
        CloseTb();
        if (m2e8)
            m2e8->f6();
        if (m300)
            m300->f70();
        if (m2f8 && m2f8->FUN_0076b6a0())
            m2f8->FUN_0076e470();
        CloseTail();
    }
    __forceinline void CloseAdv() {
        if (m2e8 && m2e8->f9())
            m2e8->f7();
    }
};
#pragma code_seg(".text$007E7830")
void View::HandleAdviceLinkMessage(AMsg* msg)
{
    Loc* loc = 0;
    if (!m18c)
        return;
    m18c->f37(0xc988bc79, 0x8810, &loc);
    if (!loc)
        return;
    loc->f5(1, 1);
    S4 s;
    switch (msg->a) {
    case kSC4MessageAdvisors_BudgetWindow: {
        Obj* o = m2e8->m10->f3();
        if (o)
            o->add();
        uint id = msg->b;
        switch (id) {
        case 0xca5bdfb0:
            if (m374 == 0)
                HideAdvA();
            id = 0xaa3ac40f;
            m370 = 0x41;
            m374 = 0;
            break;
        case 0x4a5bdfb8:
            if (m374 == 0)
                HideAdvA();
            id = 0xaa3ac40e;
            m370 = 0x41;
            m374 = 0;
            break;
        }
        if (o) {
            s.c = id;
            s.d = 0;
            s.a = 3;
            s.b = 0x287259f6;
            sub.f147(o, &s);
            o->rel();
        }
        break;
    }
    case kSC4MessageAdvisors_GraphWindow:
        if (m374 == 0) {
            CloseTb();
            CloseAdv();
            if (m300)
                m300->f70();
            if (m2f8)
                m2f8->FUN_0076e420();
            CloseTail();
        }
        m370 = 0x15200002;
        m374 = 0;
        if (m2f8)
            m2f8->FUN_0076e4b0(msg->b);
        break;
    case kSC4MessageAdvisors_DataMapWindow:
        if (m374 == 0) {
            CloseTb();
            CloseAdv();
            if (m300)
                m300->f69();
            if (m2f8 && m2f8->FUN_0076b6a0())
                m2f8->FUN_0076e470();
            CloseTail();
        }
        m370 = 0x99887755;
        m374 = 0;
        s.d = 0;
        s.a = 3;
        s.b = 0x287259f6;
        s.c = 0x4a32ca92;
        m300->f3(&s);
        s.c = msg->b;
        m300->f3(&s);
        break;
    }
    if (loc)
        loc->rel();
}
#pragma code_seg()


