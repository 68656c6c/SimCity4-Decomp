#include "gzcom.h"

struct cCallee_00418820 { void FUN_0041d650(); }; // 0x41d650

struct cOwner_00418820
{
    uint8_t pad0[0x5c];
    cCallee_00418820 *p;
    void FUN_00418820();
};

#pragma code_seg(".text$00418820")
void cOwner_00418820::FUN_00418820()
{
    if (p)
        p->FUN_0041d650();
}
#pragma code_seg()
