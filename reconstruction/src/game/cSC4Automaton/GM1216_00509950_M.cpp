#include "SC4MessageIDs.h"
struct I509 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Msg509 {
    static void* operator new(unsigned n);
    Msg509();
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void S2c(I509*);
        virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
        virtual void S40(int);
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
        virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
        virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
        virtual void S84(int);
    char unknown_0x04[0x28];
};
struct D509 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Send(Msg509*, int); };
extern D509* DAT_00b43ccc;
void* FUN_004ecd60();
int FUN_004f7bb0();
struct A509 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Id(); char unknown_0x04[0x88]; int m8c; bool StartSFX(I509* s); };
struct P509 { I509* p; P509() : p(0) {} ~P509() { if (p) p->Release(); } };
#pragma code_seg(".text$00509950")
bool A509::StartSFX(I509* s)
{
    if (s) {
        (void)(FUN_004ecd60() ? s : P509().p);
        m8c = FUN_004f7bb0();
        Msg509* m = new Msg509;
        m->AddRef();
        m->SetType(kSC4MessageAutomataPlaySFX);
        m->S84(Id());
        m->S2c(s);
        m->S40(m8c);
        DAT_00b43ccc->Send(m, 0);
        m->Release();
        return true;
    }
    return false;
}
#pragma code_seg()








