#include "gzcom.h"

struct cIObject_0043F440 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void Call() = 0; }; // slot 7 (0x1c)

struct cOwner_0043F440
{
    uint8_t pad0[0x40];
    cIObject_0043F440 *obj;
    void ShowUIHintsForUsers();
};

#pragma code_seg(".text$0043F440")
void cOwner_0043F440::ShowUIHintsForUsers()
{
    cIObject_0043F440 *o = obj;
    if (o)
        o->Call();
}
#pragma code_seg()
