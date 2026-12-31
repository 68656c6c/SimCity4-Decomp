#include "gzcom.h"

struct cIUnknown {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
    virtual void Set(uint32_t v) = 0; };

struct cThing : cIUnknown
{
    void HandleNetworkOccupantRemoved();
};

#pragma code_seg(".text$0054D820")
void cThing::HandleNetworkOccupantRemoved()
{
    Set(0);
}
#pragma code_seg()
