#include "gzcom.h"

struct cThing_0068FD30
{
    uint8_t pad0[0x670];
    uint64_t value;

    uint64_t GetTaxIncome() const;
};

#pragma code_seg(".text$0068FD30")
uint64_t cThing_0068FD30::GetTaxIncome() const
{
    return value;
}
#pragma code_seg()
