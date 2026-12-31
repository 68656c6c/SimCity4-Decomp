#include "gzcom.h"

struct cIObject_00619540 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
    virtual void Do(uint32_t) = 0; // slot 11 (0x2c)
    void Wrapper();
};

#pragma code_seg(".text$00619540")
void cIObject_00619540::Wrapper()
{
    this->Do(0x8000);
}
#pragma code_seg()
