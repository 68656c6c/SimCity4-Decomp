#include "gzcom.h"

struct Target_004A4510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void g(); };   // slot 13 (0x34)

struct Owner_004A4510
{
    uint8_t pad0[0xc];
    Target_004A4510 t;
    void SetName();
};

#pragma code_seg(".text$004A4510")
void Owner_004A4510::SetName()
{
    t.g();
}
#pragma code_seg()
