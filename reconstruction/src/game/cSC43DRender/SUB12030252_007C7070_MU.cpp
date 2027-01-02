#include "gzcom.h"
#include "cIGZGDriver.h"
#include "SC4MessageIDs.h"
struct IShutdown_007C7070 : cIGZUnknown { virtual void s3_007C7070(); virtual void Shutdown(); };
struct Dib_007C7070 : cIGZUnknown { bool Init(); };                        // 00648F00
struct MsgServ_007C7070 { virtual bool QI_007C7070(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release();
    virtual void s3_007C7070(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool UnregisterNotification(void* target, unsigned id); };
struct Item_007C7070 { char unknown_0x00[0x18]; cIGZUnknown* obj; };
struct ItemSet_007C7070 {
    int count;
    void Get(Item_007C7070** out, int* n);                          // 005F34B0
    void Clear();                                          // 005F30A0
    void Destroy();                                        // 005F3EB0
};
struct Sub11c_007C7070 { void Shutdown(); };                        // 007D2720
struct Slot_007C7070;
void ReleaseSlot_007C7070(Slot_007C7070** s);                                // 007C3B60
void* NewArray_007C7070(unsigned n);                                // 005E55E0
void DeleteArray_007C7070(void* p);                                 // 005E5620
void ReleaseCurrentTexture(cIGZGDriver *driver, int texture);   // 00604690
extern MsgServ_007C7070* g_msgServ_b43ccc_007C7070;
extern cIGZGDriver *DAT_00b4e1ec;

struct Renderer_007C7070 {
    void* vt;
    char target[8];
    bool active;
    char unknown_0x0d[7];
    cIGZUnknown* f14;
    cIGZUnknown* f18;
    char pad_0x1c[0x44 - 0x1c];
    int f44;
    cIGZUnknown* f48;
    char unknown_0x4c[4];
    cIGZUnknown* f50;
    int f54;
    char pad_0x58[0x88 - 0x58];
    cIGZUnknown* f88;
    cIGZUnknown* f8c;
    char pad_0x90[0xd8 - 0x90];
    Dib_007C7070* dib;
    char pad_0xdc[0x118 - 0xdc];
    IShutdown_007C7070* f118;
    Sub11c_007C7070* f11c;
    ItemSet_007C7070* items;
    char pad_0x124[0x188 - 0x124];
    Slot_007C7070* s188;
    Slot_007C7070* s18c;
    Slot_007C7070* s190;
    Slot_007C7070* s194;
    cIGZUnknown* f198;
    cIGZUnknown* f19c;

    void ReleaseObjects_007C7070();                                 // 007C6E30
    bool Shutdown();
};

#pragma code_seg(".text$007C7070")
bool Renderer_007C7070::Shutdown()
{
    if (active)
    {
        if (f44)
            f44 = 0;
        ReleaseObjects_007C7070();
        if (items)
        {
            int n = items->count;
            Item_007C7070** list = (Item_007C7070**)NewArray_007C7070(n * 4);
            items->Get(list, &n);
            for (int i = 0; i < n; i++)
            {
                cIGZUnknown* o = list[i]->obj;
                if (o)
                    o->Release();
                list[i]->obj = 0;
            }
            items->Clear();
            DeleteArray_007C7070(list);
        }
        ReleaseSlot_007C7070(&s188);
        ReleaseSlot_007C7070(&s18c);
        ReleaseSlot_007C7070(&s190);
        ReleaseSlot_007C7070(&s194);
        f11c->Shutdown();
        MsgServ_007C7070* ms = g_msgServ_b43ccc_007C7070;
        if (ms)
        {
            ms->UnregisterNotification(target, 0x6acb92a9);
            ms->UnregisterNotification(target, 0x8acaa95f);
            ms->UnregisterNotification(target, kSC4MessageViewZRChange2);
            ms->UnregisterNotification(target, kSC4MessageViewZRChange3);
            ms->UnregisterNotification(target, kSC4MessageViewTChange3);
            ms->UnregisterNotification(target, kSC4MessageRedisplayTerrain);
            ms->UnregisterNotification(target, kSC4MessagePostViewRefresh);
            ms->UnregisterNotification(target, kSC4MessagePostCityInit);
            ms->UnregisterNotification(target, 0xc9f775bb);
            ms->UnregisterNotification(target, 0xc53d10aa);
            ms->UnregisterNotification(target, 0x4348b111);
            ms->UnregisterNotification(target, kSC4MessageCameraUpdated);
        }
        if (f118)
        {
            f118->Shutdown();
            f118->Release();
            f118 = 0;
        }
        if (f50)
        {
            f50->Release();
            f50 = 0;
        }
        if (f54)
        {
            if (DAT_00b4e1ec)
                ReleaseCurrentTexture(DAT_00b4e1ec, f54);
            f54 = 0;
        }
        if (f88)
        {
            f88->Release();
            f88 = 0;
        }
        if (f8c)
        {
            f8c->Release();
            f8c = 0;
        }
        if (f14)
        {
            f14->Release();
            f14 = 0;
        }
        if (f18)
        {
            f18->Release();
            f18 = 0;
        }
        if (f198)
        {
            f198->Release();
            f198 = 0;
        }
        if (f19c)
        {
            f19c->Release();
            f19c = 0;
        }
        if (dib)
        {
            dib->Init();
            dib->Release();
            dib = 0;
        }
        if (f48)
        {
            cIGZUnknown* t = f48;
            f48 = 0;
            t->Release();
        }
        if (items)
        {
            ItemSet_007C7070* t = items;
            t->Destroy();
            DeleteArray_007C7070(t);
        }
        items = 0;
        active = false;
    }
    return true;
}
#pragma code_seg()
