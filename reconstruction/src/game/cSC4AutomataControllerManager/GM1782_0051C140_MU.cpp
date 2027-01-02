#include "SC4MessageIDs.h"
void RZSTLFree(void *block);
extern void *PTR_00a80810_0051C140[];
struct RZS51_0051C140 {
    void **vt;
    struct Inner_0051C140 { char *b, *e, *c; ~Inner_0051C140() { if (b) RZSTLFree(b); } } s;
    int rc;
    RZS51_0051C140(const char *);   // 0x408480
    ~RZS51_0051C140() { vt = PTR_00a80810_0051C140; }
};
template<int N> struct Idx_0051C140 {};
template<int N> struct Fill : Fill<N-1> { virtual void f(Idx_0051C140<N>); };
template<> struct Fill<0> { virtual void f(Idx_0051C140<0>); };
struct IRef_0051C140 { virtual void vfn_0x00(); virtual void AddRef(); };
struct IApp_0051C140 : Fill<47> { virtual IRef_0051C140 *Get30(); };   // 0xc0
struct IApp2_0051C140 : Fill<85> { virtual IRef_0051C140 *Get56(); };  // 0x158
struct IMsgSvr_0051C140 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Add(void *, unsigned); };  // 0x14
struct IPrefs_0051C140 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Set(unsigned, RZS51_0051C140 &); };  // 0xc
struct IFw_0051C140 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual bool Ok(); };  // 0x54
extern IApp_0051C140 *DAT_00b43cec_0051C140;
extern IMsgSvr_0051C140 *DAT_00b43ccc_0051C140;
extern IMsgSvr_0051C140 *DAT_00b43cac_0051C140;
extern IFw_0051C140 *DAT_00b43c94_0051C140;
extern const char *DAT_00b09a10_0051C140;
IMsgSvr_0051C140 *__cdecl FUN_00602600_0051C140();
struct Sub51_0051C140 { void FUN_0051c090(); };
struct C51_0051C140 {
    int f0;
    char f4[4];
    char f8[8];
    bool inited;
    char pad_0x11[7];
    IRef_0051C140 *f18;
    Sub51_0051C140 f1c;
    char pad_0x20[0x44 - 0x20];
    IRef_0051C140 *f44;
    bool Init();
};
#pragma code_seg(".text$0051C140")
bool C51_0051C140::Init()
{
    if (!inited)
    {
        f1c.FUN_0051c090();
        if (!f18)
        {
            f18 = ((IApp2_0051C140 *)DAT_00b43cec_0051C140)->Get56();
            f18->AddRef();
        }
        if (!f44)
        {
            f44 = DAT_00b43cec_0051C140->Get30();
            f44->AddRef();
        }
        IMsgSvr_0051C140 *ms = DAT_00b43ccc_0051C140;
        if (ms)
        {
            ms->Add(f8, kSC4MessageInsertOccupant);
            ms->Add(f8, kSC4MessageRemoveOccupant);
            ms->Add(f8, kSC4MessagePostCityInit);
            ms->Add(f8, kSC4MessageNetworkOccupantUsableChange);
            ms->Add(f8, 0x44778230);
            ms->Add(f8, 0xaa1d07f3);
            ms->Add(f8, kSC4MessageViewZRChange3);
            ms->Add(f8, kSC4MessageViewTChange3);
            ms->Add(f8, 0xaa375fe8);
            ms->Add(f8, kSC4MessageMouseScrollBegin);
            ms->Add(f8, kSC4MessageMouseScrollEnd);
            ms->Add(f8, kSC4MessageOccupantGroupChanged);
        }
        IMsgSvr_0051C140 *m2 = FUN_00602600_0051C140();
        if (m2)
            m2->Add(f8, 0xc0);
        IMsgSvr_0051C140 *m3 = DAT_00b43cac_0051C140;
        if (m3 && DAT_00b43c94_0051C140->Ok())
        {
            ((IPrefs_0051C140 *)m3)->Set(0xaba2b5bb, RZS51_0051C140(DAT_00b09a10_0051C140));
            m3->Add(f4, 0);
        }
        inited = true;
    }
    return true;
}
#pragma code_seg()
