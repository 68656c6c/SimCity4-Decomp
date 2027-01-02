#include "cIGZMessageServer2.h"
#include "cISC4AudioScapeManager.h"
#include "SC4MessageIDs.h"
struct cIGZFrameWork_004F0740 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSystemService(unsigned, unsigned, void**); };
cIGZFrameWork_004F0740* RZGetFramework();
extern void* g_rzstr_vt_004F0740[];
void RZSTLFree(void *block);
struct cIGZString {
    void* vt; char* b; char* e; char* c; unsigned rc;
    cIGZString* Ctor(const char*);
    __forceinline void Dtor() { vt = g_rzstr_vt_004F0740; if (b) RZSTLFree(b); }
};
struct SPMsg_004F0740 {
    cIGZMessageServer2* p;
    __forceinline SPMsg_004F0740() { p = 0; cIGZFrameWork_004F0740* fw = RZGetFramework(); if (fw) fw->GetSystemService(0x4fa845b, 0x652294c7, (void**)&p); }
    void Dtor();
};
struct SPAsm_004F0740 {
    cISC4AudioScapeManager* p;
    __forceinline SPAsm_004F0740() { p = 0; cIGZFrameWork_004F0740* fw = RZGetFramework(); if (fw) fw->GetSystemService(0x49e50ba1, 0x29e39db4, (void**)&p); }
    void Dtor();
};
struct cSC4AudioEventHandlerDisasterFire_004F0740 {
    char unknown_0x00[0x14]; bool inited; char unknown_0x15[7]; cISC4AudioScapeManager* mgr;
    bool Init();
};
#pragma code_seg(".text$004F0740")
bool cSC4AudioEventHandlerDisasterFire_004F0740::Init()
{
    if (inited)
        return true;
    SPMsg_004F0740 ms;
    if (!ms.p)
    {
        ms.Dtor();
        return false;
    }
    void* owner = (char*)this - 4;
    ms.p->AddNotification(reinterpret_cast<cIGZMessageTarget2 *>(owner), kSC4MessageInsertOccupant);
    ms.p->AddNotification(reinterpret_cast<cIGZMessageTarget2 *>(owner), kSC4MessageRemoveOccupant);
    ms.p->AddNotification(reinterpret_cast<cIGZMessageTarget2 *>(owner), kSC4MessagePostCityInit);
    SPAsm_004F0740 as;
    cISC4AudioScapeManager* o = mgr;
    cISC4AudioScapeManager* n = as.p;
    if (n != o)
    {
        if (n)
            n->AddRef();
        mgr = n;
        if (o)
            o->Release();
    }
    if (!mgr)
    {
        as.Dtor();
        ms.Dtor();
        return false;
    }
    bool bad;
    {
        cISC4AudioScapeManager* m = mgr;
        cIGZString s;
        bad = !m->CreateLayer(*s.Ctor("Fires"), 0x49e4ce85, 0, 100.0f);
        s.Dtor();
    }
    if (bad)
    {
        as.Dtor();
        ms.Dtor();
        return false;
    }
    mgr->RegisterLayerSound(0x49e4ce85, 0x29dc19ef, 1, 0, 1, 9);
    mgr->RegisterLayerSound(0x49e4ce85, 0x9dc19a2, 1, 0, 10, 0x31);
    mgr->RegisterLayerSound(0x49e4ce85, 0x9dc1982, 1, 0, 0x32, 0x7fffffff);
    inited = true;
    as.Dtor();
    ms.Dtor();
    return true;
}
#pragma code_seg()
