// flags: o1
#include "gzcom.h"

struct cIUnknown9 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual uint32_t QueryInterface(uint32_t, void*, uint32_t) = 0; // slot 9 (0x24)
};

struct cWin
{
    uint8_t pad0[4];
    cIUnknown9 *obj; // +0x4

    bool GZOnMouseUpL(uint32_t, uint32_t, uint32_t);
};

#pragma code_seg(".text$009CFEF0")
bool cWin::GZOnMouseUpL(uint32_t, uint32_t, uint32_t)
{
    obj->QueryInterface(0xf, this, 0);
    return true;
}
#pragma code_seg()
