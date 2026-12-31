#include "gzcom.h"

struct cTarget_007C22D0
{
    void FUN_007ce080(); // 0x7ce080
};

struct cOwner_007C22D0
{
    uint8_t pad0[0x8c];
    cTarget_007C22D0 *target;

    void ZoomIn();
};

#pragma code_seg(".text$007C22D0")
void cOwner_007C22D0::ZoomIn()
{
    target->FUN_007ce080();
}
#pragma code_seg()
