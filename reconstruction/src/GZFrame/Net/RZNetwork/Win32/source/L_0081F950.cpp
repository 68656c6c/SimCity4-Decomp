// flags: o1
#include "gzcom.h"

struct cIUnknown_0081F950 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual uint32_t StartAsyncCustomNotification(uint32_t) = 0; // slot 20 (0x50)
};

struct cOwner_0081F950 : cIUnknown_0081F950
{
    uint32_t StartAsyncStandardNotification();
};

#pragma code_seg(".text$0081F950")
uint32_t cOwner_0081F950::StartAsyncStandardNotification()
{
    return StartAsyncCustomNotification(0x37);
}
#pragma code_seg()
