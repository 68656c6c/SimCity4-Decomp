#include <string>
#include "gzcom.h"
#include "cRZString.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

extern "C" void __cdecl RZStringSprintf_004CCF60(cRZString *string, const char *format, ...);
struct Val585_004CCF60 {
    V64 V4 V4
    virtual unsigned count();
    V4 V1 V1 V1
    virtual float degrade_004CCF60();
};
struct Prop585_004CCF60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Val585_004CCF60* get();
};
struct Holder585_004CCF60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual Prop585_004CCF60* find(unsigned id);
};
struct Occ585_004CCF60 {
    virtual char QI(unsigned id, void* out);
    virtual void vfn_0x04();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Holder585_004CCF60* holder();
};
struct Bld585_004CCF60 {
    int x0;
    int wealth;
    unsigned short cap;
};
struct BO585_004CCF60 {
    virtual void vfn_0x00(); virtual void vfn_0x04();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual Bld585_004CCF60* get();
};
struct Power585_004CCF60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char consumed(Occ585_004CCF60* o, int* v);
    virtual char produced(Occ585_004CCF60* o, unsigned* cap, unsigned* used);
};
struct Mgr585_004CCF60 {
    V16 V16 V16 V4 V1
    virtual char capacity(unsigned id, Occ585_004CCF60* o, unsigned* v);
    V1
    virtual char reduction(Occ585_004CCF60* o, float* v);
};
struct Water585_004CCF60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual char watered(Occ585_004CCF60* o);
    virtual unsigned produced(Occ585_004CCF60* o);
};
extern Power585_004CCF60* g_power585_004CCF60;
extern Mgr585_004CCF60* g_mgr585_004CCF60;
extern Water585_004CCF60* g_water585_004CCF60;
extern "C" char __cdecl getprop585_004CCF60(Holder585_004CCF60* h, unsigned id, unsigned* v);

#pragma code_seg(".text$004CCF60")
void DescribeBuilding_004CCF60(Occ585_004CCF60* occ, cRZString* out)
{
    BO585_004CCF60* bo = 0;
    Bld585_004CCF60 *bld;
    if (occ->QI(0x87dda3a9, &bo))
    {
        bld = bo->get();
        if (bld->cap != 0)
        {
            cRZString s;
            RZStringSprintf_004CCF60(&s, "Capacity: %d\n", (unsigned)bld->cap);
            out->append(s);
        }
        switch (bld->wealth)
        {
            case 3:
            out->append("Wealth $$$\n");
            break;
            case 2:
            out->append("Wealth $$\n");
            break;
            case 1:
            out->append("Wealth $\n");
            break;
        }
        bo->Release();
        bo = 0;
    }
    Power585_004CCF60* pw = g_power585_004CCF60;
    int consumed;
    if (pw->consumed(occ, &consumed))
    {
        cRZString s;
        RZStringSprintf_004CCF60(&s, "Power consumed: %d\n", consumed);
        out->append(s);
    }
    unsigned pcap, pused;
    if (pw->produced(occ, &pcap, &pused))
    {
        cRZString s;
        RZStringSprintf_004CCF60(&s, "Power produced: %d\n", pcap);
        out->append(s);
        if (pcap != 0)
        {
            RZStringSprintf_004CCF60(&s, "Power capacity used: %d%%\n", pused * 100 / pcap);
            out->append(s);
        }
    }
    Holder585_004CCF60* h = occ->holder();
    Mgr585_004CCF60* mgr = g_mgr585_004CCF60;
    unsigned wcap;
    if (mgr->capacity(0xa8ebcf0c, occ, &wcap))
    {
        cRZString s;
        RZStringSprintf_004CCF60(&s, "Incinerator Capacity: %d\n", wcap);
        out->append(s);
        Prop585_004CCF60* p = h->find(0xa8fcdba8);
        if (wcap != 0 && p != 0)
        {
            RZStringSprintf_004CCF60(&s, "Incinerator capacity used: %d%%\n", p->get()->count() * 100 / wcap);
            out->append(s);
        }
    }
    if (mgr->capacity(0x48ebd0b1, occ, &wcap))
    {
        unsigned maxgen;
        cRZString s;
        RZStringSprintf_004CCF60(&s, "Waste to energy capacity: %d\n", wcap);
        out->append(s);
        Prop585_004CCF60* p = h->find(0x28fcdbb0);
        if (wcap != 0 && p != 0)
        {
            RZStringSprintf_004CCF60(&s, "Waste to energy capacity used: %d%%\n", p->get()->count() * 100 / wcap);
            out->append(s);
        }
        if (getprop585_004CCF60(h, 0x8fd1613, &maxgen))
        {
            RZStringSprintf_004CCF60(&s, "Max power generated: %d%\n", maxgen);
            out->append(s);
        }
    }
    if (mgr->capacity(0xc8ebd131, occ, &wcap))
    {
        cRZString s;
        RZStringSprintf_004CCF60(&s, "Water treatment capacity: %d\n", wcap);
        out->append(s);
        {
            Prop585_004CCF60* p = h->find(0x8fcdb69);
            if (wcap != 0)
            {
                if (p != 0)
                {
                    RZStringSprintf_004CCF60(&s, "Water treatment capacity used: %d%%\n", p->get()->count() * 100 / wcap);
                    out->append(s);
                }
            }
        }
    }
    float pct = 0.0f;
    if (mgr->reduction(occ, &pct))
    {
        cRZString s;
        float pct_ip59 = pct * 100.0f + 12582912.0f;
        RZStringSprintf_004CCF60(&s, "Recycling center %% reduction: %d%%\n", *(int*)&pct_ip59 + (int)0xb4c00000);
        out->append(s);
    }
    Prop585_004CCF60* p = h->find(0xc8ed2d84);
    if (p != 0)
    {
        unsigned n = p->get()->count();
        if (n > 0)
        {
            Water585_004CCF60* ws = g_water585_004CCF60;
            cRZString s;
            RZStringSprintf_004CCF60(&s, "Water consumed: %d", n);
            out->append(s);
            if (ws->watered(occ))
            {
                out->append(" (watered)\n");
            }
            else
            {
                out->append(" (unwatered)\n");
            }
        }
    }
    p = h->find(0x88ed3303);
    if (p != 0)
    {
        unsigned n = p->get()->count();
        if (n > 0)
        {
            Water585_004CCF60* ws = g_water585_004CCF60;
            cRZString s;
            RZStringSprintf_004CCF60(&s, "Water Produced: %d//%d\n", ws->produced(occ), n);
            out->append(s);
        }
    }
    p = h->find(0xc910b4cf);
    if (p != 0)
    {
        float d = p->get()->degrade_004CCF60();
        if (d > 0.0f)
        {
            {
                cRZString s;
                RZStringSprintf_004CCF60(&s, "Age Degradation: %02.2f%%\n", d * 100.0);
                out->append(s);
            }
        }
    }
}
#pragma code_seg()
