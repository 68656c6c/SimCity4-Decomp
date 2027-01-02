#include "gzcom.h"

struct cOwner_0068FD20
{
    uint8_t pad0[0x7a0];
    uint64_t value;
    uint64_t GetMinAllowableFunds();
};

#pragma code_seg(".text$0068FD20")
uint64_t cOwner_0068FD20::GetMinAllowableFunds()
{
    return value;
}
#pragma code_seg()
