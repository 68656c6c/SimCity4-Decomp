//@@block 00556260
#include <algorithm>

#pragma code_seg(".text$00556260")
struct C556260 { char pad_0xad[0x2c4]; int b; int e; char F5059c0(int x); char F(int x); };
char C556260::F(int x)
{
    int *en = (int *)e;
    if (std::find((int *)b, en, x) != en)
    {
        return 0;
    }
    return F5059c0(x);
}
#pragma code_seg()









