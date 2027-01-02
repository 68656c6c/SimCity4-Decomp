#include <list>
#include "gzcom.h"
#include "SC4MessageIDs.h"
struct IChk_006EA1C0_006EA1C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Is(unsigned); };
struct IOcc_006EA1C0_006EA1C0 : cIGZUnknown { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual IChk_006EA1C0_006EA1C0 *Type(); };
struct IMsg_006EA1C0_006EA1C0 : cIGZUnknown { virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int A24(); virtual IOcc_006EA1C0_006EA1C0 *Occ();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int B38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual cIGZUnknown *Obj80(); };
struct ILotMgr_006EA1C0_006EA1C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void *Get38(IOcc_006EA1C0_006EA1C0 *); };
struct Item_006EA1C0_006EA1C0 { void Upd(); };
struct A_006EA1C0_006EA1C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void S40(); };
struct B_006EA1C0_006EA1C0 { virtual bool DoMessage(IMsg_006EA1C0_006EA1C0 *m); };
struct T_006EA1C0_006EA1C0 : A_006EA1C0_006EA1C0, B_006EA1C0_006EA1C0 {
    char pad_0x8[0x24 - 0x8];
    ILotMgr_006EA1C0_006EA1C0 *lotMgr;
    char pad_0x28[0x44 - 0x28];
    std::list<Item_006EA1C0_006EA1C0 *> items;
    void F6e9980_006EA1C0();
    bool Fn_006EA1C0(IOcc_006EA1C0_006EA1C0 *);
    void Add(void *);
    void Msg_006EA1C0(cIGZUnknown *, int, int);
    bool DoMessage(IMsg_006EA1C0_006EA1C0 *m);
};
#pragma code_seg(".text$006EA1C0")
bool T_006EA1C0_006EA1C0::DoMessage(IMsg_006EA1C0_006EA1C0 *m)
{
    switch (m->GetType())
    {
    case kSC4MessageSimNewMonth:
        S40();
        F6e9980_006EA1C0();
        break;
    case kSC4MessagePostCityInit:
    {
        for (std::list<Item_006EA1C0_006EA1C0 *>::iterator it = items.begin(); it != items.end(); ++it)
            (*it)->Upd();
        break;
    }
    case kSC4MessageInsertOccupant:
    {
        IOcc_006EA1C0_006EA1C0 *o = m->Occ();
        if (o)
            o->AddRef();
        if (!o->Type()->Is(0x29244db) && Fn_006EA1C0(o))
        {
            void *r = lotMgr->Get38(o);
            if (r)
                Add(r);
        }
        o->Release();
        break;
    }
    case 0xe8bda2e7:
    {
        int a = m->A24();
        int b = m->B38();
        cIGZUnknown *p = 0;
        m->Obj80()->QueryInterface(0xe818fced, (void **)&p);
        if (p)
        {
            Msg_006EA1C0(p, a, b);
            p->Release();
        }
        break;
    }
    }
    return true;
}
#pragma code_seg()
