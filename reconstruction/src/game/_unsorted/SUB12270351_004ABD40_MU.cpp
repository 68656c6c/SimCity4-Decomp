#include <list>
#include <new>
#include <stddef.h>
#include "cISC4App.h"
#include "cISC4City.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "SC4MessageIDs.h"


#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct F6Msg_004ABD40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned long f4();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void f9();
    virtual void *f10();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void f14();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual int f19();
};
struct F6Ref_004ABD40 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
template <class T> class AutoRef_004ABD40_004ABD40
{
public:
    AutoRef_004ABD40_004ABD40(const AutoRef_004ABD40_004ABD40 &other) : p(other.p) { if (p) p->AddRef(); }
    ~AutoRef_004ABD40_004ABD40() { if (p) p->Release(); }
private:
    T *p;
};
typedef AutoRef_004ABD40_004ABD40<F6Ref_004ABD40> tItem_004ABD40_004ABD40;
typedef std::list<tItem_004ABD40_004ABD40, cGZAllocatorServiceSTLAllocator<tItem_004ABD40_004ABD40> > tItemList_004ABD40_004ABD40;
extern cISC4City *DAT_00b43cec_004ABD40;
extern cISC4App *DAT_00b43c94_004ABD40;
struct F6Sub_004ABD40 { void FUN_004a8570(); };
struct F6City0_004ABD40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void f24(cISC4City *);
};
struct F6Target_004ABD40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char DoMessage(F6Msg_004ABD40 *message);
};
struct F6City_004ABD40 : F6City0_004ABD40, F6Target_004ABD40 {
    char p8[0x8c];
    F6Sub_004ABD40 s90;
    char p91[0xb];
    unsigned char needsRefresh;
    char p9d[0x188 - 0x9d];
    tItemList_004ABD40_004ABD40 items;            // +0x188
    tItemList_004ABD40_004ABD40 pendingItems;     // +0x18c
    char DoMessage(F6Msg_004ABD40 *message);
    void FUN_004a9580();
    void FUN_004a9220();
    void FUN_004aa6d0();
    void FUN_004a9890(cISC4City *);
    void FUN_004a9970(cISC4City *);
};
#pragma code_seg(".text$004ABD40")
char F6City_004ABD40::DoMessage(F6Msg_004ABD40 *message)
{
    unsigned long type = message->f4();
    cISC4City *sim = DAT_00b43cec_004ABD40;
    if (type != kSC4MessagePostLoad && (type != kSC4MessagePostCityShutdown || sim != message->f10()))
    {
        void *currentCity = DAT_00b43c94_004ABD40->GetRegionalCity();
        F6City_004ABD40 *city = this;
        switch (type)
        {
        case kSC4MessageTerrainReconcilation:
            if (currentCity == city && sim)
            {
                message->f9();
                message->f14();
                bool forced = message->f19() != 0;
                char running = sim->GetEstablished();
                if (!running || forced || needsRefresh)
                {
                    s90.FUN_004a8570();
                    if (needsRefresh)
                        city->FUN_004a9580();
                }
                if (!running || forced || needsRefresh)
                    city->FUN_004a9220();
                city->FUN_004aa6d0();
                needsRefresh = 0;
                return 1;
            }
            break;
        case kSC4MessagePostCityInit:
            if (currentCity == city && sim)
            {
                city->f24(sim);
                return 1;
            }
            break;
        case kSC4MessagePreSave:
            if (currentCity == city && sim)
            {
                city->f24(sim);
                city->FUN_004a9890(sim);
                city->FUN_004a9970(sim);
                return 1;
            }
            break;
        }
        return 1;
    }
    while (!pendingItems.empty())
    {
        items.push_back(pendingItems.back());
        pendingItems.pop_back();
    }
    return 1;
}
