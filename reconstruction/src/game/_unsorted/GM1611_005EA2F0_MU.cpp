//@@block 005EA2F0
#include <vector>
typedef unsigned int u32_005EA2F0;
struct G97F_005EA2F0_005EA2F0 { char pad[0xc]; std::vector<u32_005EA2F0*> v; void Add(u32_005EA2F0 *g); };
#pragma code_seg(".text$005EA2F0")
void G97F_005EA2F0_005EA2F0::Add(u32_005EA2F0 *g)
{
    if (g) {
        v.push_back(g);
    }
}
#pragma code_seg()



