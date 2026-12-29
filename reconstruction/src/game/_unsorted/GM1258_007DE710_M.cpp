//@@block 007DE710
#include <string>

#pragma code_seg(".text$007DE710")
struct S20_007DE710 { int a; std::string v1; std::string v2; char c, d, e; };
void Fill_007DE710(S20_007DE710 *first, S20_007DE710 *last, const S20_007DE710 &val)
{
    for (; first != last; ++first)
        *first = val;
}
#pragma code_seg()



