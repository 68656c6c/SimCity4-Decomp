#include <vector>
//@@block 00612610
struct E61_00612610 { int a, b, c, d; E61_00612610(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {} };
struct N61_00612610 { char pad_0xad[0x5c]; std::vector<E61_00612610> v; void Add(int a, int b, int c, int d); };
#pragma code_seg(".text$00612610")
void N61_00612610::Add(int a, int b, int c, int d)
{
    v.push_back(E61_00612610(a, b, c, d));
}
#pragma code_seg()


