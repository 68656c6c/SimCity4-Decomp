#include <vector>

struct R624_00624130_00624130 { int a, b, c, d, e, f, g, h; };
struct E62_00624130_00624130 { char unknown_0x00[0xd8]; std::vector<R624_00624130_00624130> v; int Last(); };

#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$00624130")
int E62_00624130_00624130::Last()
{
    if (!v.empty())
        return v.back().b;
    return -1;
}
#pragma code_seg()
