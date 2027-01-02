#include <vector>
#include "SC4MessageIDs.h"
struct P267_004FBA20_005D1300;
struct B0_005D1300 { virtual void b0_005D1300(); };
struct B4_005D1300 { virtual void b4_005D1300(); };
struct Occ8_005D1300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool IsInit_005D1300();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58();
    virtual void SetFlag(int); virtual bool Init(); };
struct MsgServ_005D1300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool AddNotification(B4_005D1300*, unsigned); };
extern MsgServ_005D1300* g_msgServ_005D1300;
MsgServ_005D1300* SL_ATM_005D1300();
extern char g_staticInitDone_005D1300;
typedef std::vector<P267_004FBA20_005D1300*> TexVec_005D1300;
struct RKey_005D1300 { unsigned type, group, inst; };
struct TexFactory_005D1300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Get(const RKey_005D1300&, P267_004FBA20_005D1300**); };
struct SvcMgr_005D1300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSvc(unsigned, unsigned, void**); };
SvcMgr_005D1300* RZGetSvcMgr_005D1300();
struct TexSvcPtr_005D1300 {
  TexFactory_005D1300* p;
  __forceinline TexSvcPtr_005D1300() { p = 0; SvcMgr_005D1300* m = RZGetSvcMgr_005D1300(); if (m) m->GetSvc(0x1ac0e11a, 0xfac0e219, (void**)&p); }
  ~TexSvcPtr_005D1300();
  TexFactory_005D1300* operator->() { return p; }
};
struct RenderState_005D1300 { void Pack(int, int, int, int, int, int, int, int, int, int, int, float, int, int); };
extern unsigned g_texBase_005D1300[6];
struct TexVecPod_005D1300 { P267_004FBA20_005D1300** b; P267_004FBA20_005D1300** e; P267_004FBA20_005D1300** c; };
struct TexVecVec_005D1300 {
  TexVec_005D1300* b; TexVec_005D1300* e; TexVec_005D1300* c;
  bool empty() const { return b == e; }
  TexVec_005D1300& operator[](int i) { return b[i]; }
  void resize(unsigned n, const TexVecPod_005D1300& x);
};
struct CO_005D1300 : B0_005D1300, B4_005D1300, Occ8_005D1300 {
  char pad_0xc[0xf8 - 0xc];
  RenderState_005D1300 rs;
  char pad_0xf9[0x118 - 0xf9];
  TexVecVec_005D1300 tex;
  bool Init();
  void StaticInit_005D1300();
};
#pragma code_seg(".text$005D1300")


bool CO_005D1300::Init()
{
    if (!IsInit_005D1300())
    {
        Occ8_005D1300::Init();
        if (!g_staticInitDone_005D1300)
        {
            StaticInit_005D1300();
        }
        g_msgServ_005D1300->AddNotification(this, kSC4MessageSimNewDay);
        g_msgServ_005D1300->AddNotification(this, kSC4MessageViewZRChange3);
        g_msgServ_005D1300->AddNotification(this, kSC4MessagePostViewFilterChange);
        g_msgServ_005D1300->AddNotification(this, kSC4MessagePostCityInit);
        SL_ATM_005D1300()->AddNotification(this, 0x80);
        if (tex.empty())
        {
            {
            TexVecPod_005D1300 empty;
            empty.b = 0; empty.e = 0; empty.c = 0;
            tex.resize(6, empty);
            }
            for (int i = 0; i < 6; i++)
                tex[i].resize(5);
            TexSvcPtr_005D1300 sp;
            for (int k = 0; k < 6; k++)
            {
                for (int j = 0; j < 5; j++)
                {
                    RKey_005D1300 key;
                    key.type = 0x7ab50e44;
                    key.group = 0x1abe787d;
                    key.inst = g_texBase_005D1300[k] + j;
                    sp->Get(key, &tex[k][j]);
                }
            }
        }
        rs.Pack(1, 1, 1, 0, 1, 1, 0, 3, 4, 5, -1, -1.0f, 1, -1);
        SetFlag(0x5007);
    }
    return true;
}
