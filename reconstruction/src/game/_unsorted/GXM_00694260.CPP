#include "gzcom.h"

struct cThing_00694260
{
    uint8_t pad0[0x848];
    uint64_t pair;
    uint64_t GetTotalYearlyExpense();
};

#pragma code_seg(".text$00694260")
uint64_t cThing_00694260::GetTotalYearlyExpense()
{
    return pair;
}
#pragma code_seg()
