//@@block 006EAA60
#include <list>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct Strm_006EAA60 { V4 V1 V1 virtual bool RdS16(short*); virtual bool RdU16(unsigned short*); V1 virtual bool RdStr(void*); };
extern "C" void* FUN_005e55e0_006EAA60(unsigned);
extern int g_b0d418_006EAA60;
extern void *const VT_Item_00ab2760_006EAA60[];
struct Item_006EAA60 { int vt; int f4; int f8; char fc; char pd; short fe; short f10; short p12; int f14; char f18; char f19; short p1a; int f1c, f20, f24; };
struct PBase_006EAA60 { void readTunableVars(); };
struct PD_006EAA60 { int f0; char f04; char pad_u1[7]; char f0c[0x20]; int f2c; char pad_0x30[0xc]; std::list<Item_006EAA60*> f3c; int* f40; bool Read(Strm_006EAA60* s); };
#pragma code_seg(".text$006EAA60")
bool PD_006EAA60::Read(Strm_006EAA60* s)
{
    unsigned short ver;
    s->RdU16(&ver);
    if (ver != 1)
        return false;
    s->RdStr(f0c);
    unsigned short t;
    s->RdU16(&t);
    f2c = t;
    unsigned short n;
    s->RdU16(&n);
    if (f04 == 0)
        ((PBase_006EAA60*)((char*)this - 8))->readTunableVars();
    while (n > 0)
    {
        n--;
        Item_006EAA60* it;
        Item_006EAA60* m = (Item_006EAA60*)FUN_005e55e0_006EAA60(0x28);
        if (m != 0)
        {
            m->vt = (int)VT_Item_00ab2760_006EAA60;
            m->f4 = 0;
            m->f8 = 0;
            m->fc = 0;
            m->fe = 0;
            m->f10 = 0;
            m->f14 = g_b0d418_006EAA60;
            m->f18 = 0;
            m->f19 = 0;
            m->f1c = 0;
            m->f20 = 0;
            m->f24 = 0;
            it = m;
        }
        else
            it = 0;
        it->fc = 1;
        s->RdStr(&it->f4);
        unsigned short k;
        s->RdU16(&k);
        it->f8 = f40[k];
        s->RdS16(&it->fe);
        s->RdS16(&it->f10);
        f3c.push_back(it);
    }
    return true;
}
#pragma code_seg()
