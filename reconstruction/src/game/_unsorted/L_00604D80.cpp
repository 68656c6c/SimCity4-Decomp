#include "gzcom.h"

struct cIUnknown_00604D80 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void Query(uint32_t id) = 0; }; // slot 8 (0x20)

struct cThing_00604D80 : cIUnknown_00604D80
{
    void DoQuery();
};

#pragma code_seg(".text$00604D80")
void cThing_00604D80::DoQuery()
{
    Query(0x10000000);
}
#pragma code_seg()
