#include "gzcom.h"

struct cIUnknown05_004E2AA0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual void Unknown05_004E2AA0() = 0; }; // slot 9 (0x24)

extern cIUnknown05_004E2AA0 *gUnknown05;

#pragma code_seg(".text$004E2AA0")
void Unknown05_004E2AA0()
{
    gUnknown05->Unknown05_004E2AA0();
}
#pragma code_seg()
