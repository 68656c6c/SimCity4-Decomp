#include <vector>

struct E44_00442320_00442320 { char pad_0xad[0x30]; unsigned idx; char pad_0xad2[0x14]; std::vector<void*> v; void *Cur(); };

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
