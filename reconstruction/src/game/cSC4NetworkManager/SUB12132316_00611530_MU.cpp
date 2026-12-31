#include "gzcom.h"
typedef unsigned int uint;
typedef unsigned char uchar;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct ORF_00611530 { ORF_00611530(int); char unknown_0x00[0x10]; };
struct RP_00611530 { cIGZUnknown* p; __forceinline RP_00611530(cIGZUnknown* q) : p(q) { if (p) p->AddRef(); } };
struct Net_00611530
{
    virtual char QI(uint, Net_00611530**); virtual void AddRef(); virtual void Release();
    V4 V1 virtual char Has(uint);
    V4 virtual void Edges(int*, uint*);
    V16 V4 V4 V1 V1 virtual uchar Flags();
    V16 V1 V1 virtual void Pos(int*, int*);
};
struct LRect_00611530 { int l, t, r, b; __forceinline bool In(int x, int z) const { return x >= l && z >= t && x <= r && z <= b; } };
struct Lot_00611530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void GetRect(LRect_00611530*); };
struct LN_00611530 { LN_00611530* next; LN_00611530* prev; Net_00611530* v; };
struct Lst_00611530 { LN_00611530* head; };
struct Mgr_00611530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char Find(Net_00611530**, int, int, cIGZUnknown*); };
extern Mgr_00611530* DAT_00b43d0c_00611530;
struct Bld_00611530 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void Begin(); virtual void End();
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Add(int, int, int, int, int, int, int, int); };
extern int DAT_00aa79e4_00611530[];
extern int DAT_00aa7a18_00611530[];
extern int DAT_00aa7a28_00611530[];
struct cSC4NetworkManager_00611530
{
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Bld_00611530* Get(int, int);
    void AutoconnectLotNodes(Lot_00611530*, Lst_00611530*);
};
#pragma code_seg(".text$00611530")
void cSC4NetworkManager_00611530::AutoconnectLotNodes(Lot_00611530* lot, Lst_00611530* list)
{
    {
        RP_00611530 a1_00611530((cIGZUnknown*)new ORF_00611530(0x1f4f));
        {
            RP_00611530 a2((cIGZUnknown*)new ORF_00611530(0xb0));
            Mgr_00611530* mgr = DAT_00b43d0c_00611530;
            {
                LRect_00611530 rc;
                lot->GetRect(&rc);
                LN_00611530* end = list->head;
                for (LN_00611530* it = end->next; it != end; it = it->next)
                {
                    Net_00611530* nw = 0;
                    it->v->QI(0xa821ef94, &nw);
                    int i;
                    for (i = 0; i < 13; i++)
                    {
                        if (nw->Has(DAT_00aa79e4_00611530[i]))
                        {
                            break;
                        }
                    }
                    int idx = i;
                    RP_00611530* pf = (DAT_00aa79e4_00611530[i] & 0x1f4f) ? &a1_00611530 : &a2;
                    cIGZUnknown* filt = pf->p;
                    int x, z, w;
                    uint edges;
                    nw->Pos(&x, &z);
                    nw->Edges(&w, &edges);
                    uint m = (((edges & 0x7070707) + 0x7070707) & 0x8080808) * 0x1020408 >> 27;
                    int mask = ~(uint)nw->Flags() & m;
                    for (int d = 0; d < 4; ++d)
                    {
                        if (mask & (1 << d))
                        {
                            int nx = DAT_00aa7a18_00611530[d] + x;
                            int nz = DAT_00aa7a28_00611530[d] + z;
                            if (d < 2 || !rc.In(nx, nz))
                            {
                                Net_00611530* t = 0;
                                if (mgr->Find(&t, nx, nz, filt))
                                {
                                    while (rc.In(nx, nz))
                                    {
                                        int mx = DAT_00aa7a18_00611530[d] + nx;
                                        int mz = DAT_00aa7a28_00611530[d] + nz;
                                        if (t) { Net_00611530* q = t; t = 0; q->Release(); }
                                        if (!mgr->Find(&t, mx, mz, filt)) break;
                                        nx = mx; nz = mz;
                                    }
                                    Bld_00611530* b = Get(idx, 0);
                                    if (b != 0)
                                    {
                                        b->AddRef();
                                    }
                                    b->Begin();
                                    b->Add(x, z, nx, nz, 0, 0, 1, -1);
                                    b->End();
                                    b->Release();
                                }
                                if (t)
                                {
                                    t->Release();
                                }
                            }
                        }
                    }
                    if (nw)
                    {
                        nw->Release();
                    }
                }
            }
            if (a2.p)
            {
                a2.p->Release();
            }
        }
        if (a1_00611530.p)
        {
            a1_00611530.p->Release();
        }
    }
}
#pragma code_seg()
