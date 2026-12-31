#include <vector>

struct E7E_007E65E0_007E65E0 { char unknown_0x00[0x134]; std::vector<void*> v; void *GetCurrentViewInputControl(); };

#pragma code_seg(".text$007E65E0")
void *E7E_007E65E0_007E65E0::GetCurrentViewInputControl()
{
    if (!v.empty())
        return v.back();
    return 0;
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
