#include "gzcom.h"

struct cThing_0053C940
{
    uint8_t pad0[0xc];
    uint8_t flag;

    void Shutdown();
};

#pragma code_seg(".text$0053C940")
void cThing_0053C940::Shutdown()
{
    if (flag)
        flag = 0;
}
#pragma code_seg()
