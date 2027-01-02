#include "gzcom.h"

struct cThing_00694270
{
    uint8_t pad0[0x838];
    uint64_t value;
    uint64_t GetTotalYearlyIncome() const;
};

#pragma code_seg(".text$00694270")
uint64_t cThing_00694270::GetTotalYearlyIncome() const
{
    return value;
}
#pragma code_seg()
