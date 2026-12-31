#include "gzcom.h"
struct cIView_00637EA0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual void Call() = 0; };
struct cOwner_00637EA0
{
    uint8_t pad0[0xc];
    cIView_00637EA0 *target;
    void Func();
};
#pragma code_seg(".text$00637EA0")
void cOwner_00637EA0::Func()
{
    target->Call();
}
#pragma code_seg()
