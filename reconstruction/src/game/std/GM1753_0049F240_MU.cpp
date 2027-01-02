#include <list>
#include <algorithm>
#include "SC4MessageIDs.h"
struct Ob_0049F240 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void f4(); virtual void vfn_0x14(); virtual int f6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void f15(unsigned, unsigned);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual char f25(unsigned char*);
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78();
    virtual void f31(int); virtual char f32(int); };
struct Lk_0049F240 { virtual void vfn_0x00(); virtual void Lock(); virtual void Unlock(); };
struct Cell_0049F240 : std::list<unsigned> { void Destroy(); };
struct Row_0049F240 { Cell_0049F240** b; Cell_0049F240** e; Cell_0049F240** c; };
struct Pred_0049F240 { unsigned o; Pred_0049F240(unsigned x) : o(x) {} bool operator()(unsigned v) const { return o == (v & ~1u); } };
struct C49_0049F240 { char pad_0x0[0x38]; Row_0049F240* f_0x38;  char RemoveOccupant(Ob_0049F240* o, char flag, unsigned a); };
#pragma code_seg(".text$0049F240")
char C49_0049F240::RemoveOccupant(Ob_0049F240* o, char flag, unsigned a)
{
    char ok = 0;
    if (o)
    {
        o->AddRef();
        if (o->f32(1))
        {
            Lk_0049F240* lk = (Lk_0049F240*)((char*)this + 0x14);
            lk->Lock();
            {
                unsigned char r[4];
                Ob_0049F240* c_453 = o;
                if (c_453->f6() && c_453->f25(r))
                {
                    for (int x = r[0]; x <= r[2]; x++)
                    {
                        for (int y = r[1]; y <= r[3]; y++)
                        {
                            Cell_0049F240* c = f_0x38[x].b[y];
                            if (c)
                            {
                                std::list<unsigned>::iterator n = std::find_if(c->begin(), c->end(), Pred_0049F240((unsigned)c_453));
                                if (n != c->end())
                                {
                                    c->erase(n);
                                    if (c->empty())
                                    {
                                        c->Destroy();
                                        operator delete(c);
                                        f_0x38[x].b[y] = 0;
                                    }
                                }
                            }
                        }
                    }
                    ok = 1;
                }
            }
            lk->Unlock();
            if (ok)
            {
                o->f15(kSC4MessageRemoveOccupant, a);
                o->f31(1);
                o->Release();
            }
        }
    }
    if (flag)
    {
        if (o)
        {
            o->f4();
        }
    }
    if (o)
    {
        o->Release();
    }
    return ok;
}
#pragma code_seg()


