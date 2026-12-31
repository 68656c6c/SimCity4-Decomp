#include "gzcom.h"

struct cIView_00695910 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual double GetDouble() = 0; }; // slot 8 (0x20)

struct cOwner_00695910
{
    uint8_t pad0[0x70];
    cIView_00695910 *view; // +0x70

    int GetTotalConstructionResources();
};

#pragma code_seg(".text$00695910")
int cOwner_00695910::GetTotalConstructionResources()
{
    return (int)view->GetDouble();
}
#pragma code_seg()
