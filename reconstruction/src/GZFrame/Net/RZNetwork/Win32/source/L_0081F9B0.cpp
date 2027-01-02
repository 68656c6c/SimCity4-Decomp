#include "gzcom.h"

struct cIInterface_0081F9B0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual uint32_t Call(uint32_t*) = 0; // slot 7 (0x1c)
};

struct cOwner_0081F9B0 : cIInterface_0081F9B0
{
    uint32_t BindSocket();
};

#pragma code_seg(".text$0081F9B0")
uint32_t cOwner_0081F9B0::BindSocket()
{
    return Call(reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x12));
}
#pragma code_seg()
