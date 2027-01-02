#include "gzcom.h"
#include "SC4MessageIDs.h"
struct IFw_007A8BD0 : cIGZUnknown { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual char GetSystemService(unsigned, unsigned, void*); };
struct Fmt_007A8BD0 { int a, b; Fmt_007A8BD0(int x, int y) : a(x), b(y) {} Fmt_007A8BD0(const Fmt_007A8BD0& o) : a(o.a), b(o.b) {} };
struct ITex_007A8BD0 : cIGZUnknown {
    virtual char Create(int, int, Fmt_007A8BD0);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual char Lock(int);
    virtual void Unlock(int);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void SetColor(unsigned);
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual unsigned MakeColor(int, int, int, int);
};
struct TexRef_007A8BD0 {
    ITex_007A8BD0* p;
    ITex_007A8BD0* operator->() const { return p; }
    void Reset() { if (p) { ITex_007A8BD0* t = p; p = 0; t->Release(); } }
    ITex_007A8BD0** AsPP() { Reset(); return &p; }
};
struct IFactory_007A8BD0 : cIGZUnknown { virtual char CreateTex(ITex_007A8BD0**); };
struct IMsgSrv_007A8BD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Sub(void*, unsigned); };
struct IPal_007A8BD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void SetBg(unsigned); virtual void vfn_0x18(); virtual void SetEntry(int, unsigned); };
IFw_007A8BD0* FUN_008793ec_007A8BD0();
extern IMsgSrv_007A8BD0* DAT_00b43ccc_007A8BD0;
void* FUN_0090ffb1_007A8BD0(void*, int, unsigned);
struct SPFactory_007A8BD0 { IFactory_007A8BD0* p; void FUN_004495c0(); };
struct cSC4WinMiniMap_007A8BD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Shutdown();
    char pad_0x4[0xd8 - 4];
    char mD8[4];
    char mDC[8];
    int mE4;
    char pad_0xe8[8];
    TexRef_007A8BD0 mF0;
    char pad_0xf4[0x160 - 0xf4];
    char m160[0x400];
    char m560[0x400];
    char FUN_0099bc31_007A8BD0();
    char FUN_0099c2c3_007A8BD0();
    void FUN_007a7450_007A8BD0();
    void FUN_007a8b40_007A8BD0();
    bool Init();
};
#pragma code_seg(".text$007A8BD0")
bool cSC4WinMiniMap_007A8BD0::Init() {
    if (!FUN_0099bc31_007A8BD0()) {
        SPFactory_007A8BD0 sp;
        sp.p = 0;
        IFw_007A8BD0* f = FUN_008793ec_007A8BD0();
        if (f) f->GetSystemService(0xc416025c, 0x73283c, &sp.p);
        IFactory_007A8BD0* fac = sp.p;
        sp.FUN_004495c0();
        if (!fac->CreateTex(mF0.AsPP())) return false;
        if (!mF0->Create(mE4, mE4, Fmt_007A8BD0(9, 0x20))) {
            mF0.Reset();
            return false;
        }
        if (mF0->Lock(0x8001)) {
            mF0->SetColor(mF0->MakeColor(100, 100, 0x7f, 0));
            mF0->Unlock(0x8001);
        }
        if (!FUN_0099c2c3_007A8BD0()) {
            Shutdown();
            return false;
        }
        IMsgSrv_007A8BD0* ms = DAT_00b43ccc_007A8BD0;
        ms->Sub(mDC, kSC4MessageSeaLevelChanged);
        ms->Sub(mDC, kSC4MessageWaterHeightsChanged);
        ms->Sub(mDC, kSC4MessageTerrainHeightsChanged);
        ms->Sub(mDC, kSC4MessageZoningChange);
        ms->Sub(mDC, kSC4MessageViewZRChange3);
        ms->Sub(mDC, kSC4MessageViewTChange3);
        ms->Sub(mDC, kSC4MessagePostCityInit);
        ms->Sub(mDC, kSC4MessagePreCityShutdown);
        ms->Sub(mDC, 0xc53d10aa);
        FUN_0090ffb1_007A8BD0(m160, 0, 0x400);
        FUN_0090ffb1_007A8BD0(m560, 0, 0x400);
        IPal_007A8BD0* pal = (IPal_007A8BD0*)mD8;
        pal->SetBg(0xe57300);
        pal->SetEntry(1, 0xec00);
        pal->SetEntry(2, 0xec00);
        pal->SetEntry(3, 0xec00);
        pal->SetEntry(4, 0x7979ff);
        pal->SetEntry(5, 0x7979ff);
        pal->SetEntry(6, 0x7979ff);
        pal->SetEntry(7, 0xc7bc00);
        pal->SetEntry(8, 0xc7bc00);
        pal->SetEntry(9, 0xc7bc00);
        FUN_007a7450_007A8BD0();
        FUN_007a8b40_007A8BD0();
    }
    return true;
}
#pragma code_seg()
