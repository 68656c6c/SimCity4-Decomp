#include <vector>

struct E44_00442320_00442320 { char unknown_0x00[0x30]; unsigned idx; char unknown_0x34[0x14]; std::vector<void*> v; void *Cur(); };

#pragma code_seg()
#pragma code_seg(".text$00442320")
void *E44_00442320_00442320::Cur()
{
    if (idx < v.size())
        return v[idx];
    return 0;
}
#pragma code_seg()
#pragma code_seg()
