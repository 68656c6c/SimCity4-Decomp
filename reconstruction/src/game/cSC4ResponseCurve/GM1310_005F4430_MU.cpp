//@@block 005F4430
#include <vector>
struct G36D_005F4430 { float x, y; };
struct G36C_005F4430 { std::vector<G36D_005F4430> v; int d; G36C_005F4430(const G36C_005F4430 &o); };
#pragma code_seg(".text$005F4430")
G36C_005F4430::G36C_005F4430(const G36C_005F4430 &o)
{
    v = o.v;
    d = o.d;
}
#pragma code_seg()



