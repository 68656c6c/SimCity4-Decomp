#include "SC4MessageIDs.h"
struct Rect_4DC { int a, b, c, d; };
extern void* VT_a86364[];
struct Map_4DC { void* vt; int p[4]; void Dtor(); };
struct Reg_4DC { Rect_4DC r; Map_4DC m; void Ctor(const Rect_4DC* r, int f); };
struct IP_4DC { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual bool Test(unsigned f); };
struct ID_4DC { virtual bool QI(unsigned id, void** pp);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void GetRect(Rect_4DC* r); };
struct IM_4DC { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual ID_4DC* Data();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual unsigned Kind(); };
struct O_4DC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Update(Reg_4DC* r, int a, int b, int c, int d, int e, int f, int g, int h, int i); };
struct S_4DC { bool DoMessage(IM_4DC* msg); };
#pragma code_seg(".text$004DCA70")
bool S_4DC::DoMessage(IM_4DC* msg)
{
    if (msg->Type() != kSC4MessageInsertOccupant)
    {
        return true;
    }
    ID_4DC* d = msg->Data();
    bool go = false;
    IP_4DC* p;
    if (msg->Kind() == 0xc772bf98 && d->QI(0xa821ef94, (void**)&p))
    {
        if (!p->Test(0x80200090))
        {
            go = true;
        }
        p->Release();
        if (go)
        {
            Rect_4DC r;
            d->GetRect(&r);
            Reg_4DC reg;
            reg.Ctor(&r, 1);
            ((O_4DC*)((char*)this - 4))->Update(&reg, 0, 1, 1, 0, 1, 1, 0, 0, 0);
            reg.m.vt = VT_a86364;
            reg.m.Dtor();
        }
    }
    return true;
}
#pragma code_seg()




