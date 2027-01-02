#include <list>
#include "SC4MessageIDs.h"
struct PbEff_0057C460 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void Stop(int); };
struct PbItem_0057C460 { char pad[0x1c]; PbEff_0057C460 *eff; };
struct PbRef_0057C460 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct PbObj_0057C460 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); int pad[2]; PbRef_0057C460 *r0c; };
struct PbA_0057C460 { virtual void vfn_0x00(); int a4; };
struct PbC_0057C460 { virtual void vfn_0x00(); };
struct PbB_0057C460 { virtual void vfn_0x00(); virtual bool Shutdown(); };
struct PbHost_0057C460 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Unreg(PbC_0057C460 *who, unsigned id); };
struct PbQ0_0057C460 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); int pad; };
struct PbQ1_0057C460 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Remove(PbB_0057C460 *who); };
struct PbQ_0057C460 : PbQ0_0057C460, PbQ1_0057C460 { };
extern PbHost_0057C460 *DAT_00b43ccc_0057C460;
PbHost_0057C460 *__cdecl FUN_00602600_0057C460();
struct PbBurst_0057C460 : PbA_0057C460, PbB_0057C460, PbC_0057C460
{
    bool active;
    PbQ_0057C460 *q;
    PbRef_0057C460 *r18;
    PbRef_0057C460 *r1c;
    PbObj_0057C460 *o20;
    int x24;
    std::list<PbItem_0057C460> items;
    bool Shutdown();
};
#pragma code_seg(".text$0057C460")
bool PbBurst_0057C460::Shutdown()
{
    if (active)
    {
        active = false;
        std::list<PbItem_0057C460>::iterator end = items.end();
        for (std::list<PbItem_0057C460>::iterator it = items.begin(); it != end; ++it)
        {
            if ((*it).eff)
            {
                (*it).eff->Stop(1);
                (*it).eff->Release();
                (*it).eff = 0;
            }
        }
        items.clear();
        PbHost_0057C460 *h = FUN_00602600_0057C460();
        if (h)
            h->Unreg(this, 0xc0);
        PbHost_0057C460 *g = DAT_00b43ccc_0057C460;
        if (g)
        {
            g->Unreg(this, kSC4MessagePreViewLevelChange);
            g->Unreg(this, kSC4MessageInsertOccupant);
            g->Unreg(this, kSC4MessageRemoveOccupant);
        }
        if (r1c)
        {
            r1c->Release();
            r1c = 0;
        }
        if (r18)
        {
            r18->Release();
            r18 = 0;
        }
        PbObj_0057C460 *o = o20;
        if (o)
        {
            if (o->r0c)
            {
                o->r0c->Release();
                o->r0c = 0;
            }
            o20->Release();
            o20 = 0;
        }
        q->Remove(this);
        if (q)
        {
            q->Release();
            q = 0;
        }
    }
    return true;
}
#pragma code_seg()

