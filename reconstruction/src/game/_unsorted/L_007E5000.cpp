#include "gzcom.h"

struct cTarget_007E5000
{
    void FUN_00676020(); // 0x00676020
};

struct cSource_007E5000
{
    void FUN_007E5000();
};

#pragma code_seg(".text$007E5000")
void cSource_007E5000::FUN_007E5000()
{
    ((cTarget_007E5000 *)((char *)this - *(uint32_t *)((char *)this - 4) - 0x68))->FUN_00676020();
}
#pragma code_seg()
