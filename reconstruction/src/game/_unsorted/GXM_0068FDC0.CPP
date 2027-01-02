#include "gzcom.h"

struct cOwner_0068FDC0
{
    uint8_t pad0[0x7b8];
    uint64_t value;

    uint64_t GetCurrentBondLimit();
};

#pragma code_seg(".text$0068FDC0")
uint64_t cOwner_0068FDC0::GetCurrentBondLimit()
{
    return value;
}
#pragma code_seg()
