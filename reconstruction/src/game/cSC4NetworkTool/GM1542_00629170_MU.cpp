#include <vector>
struct E629_00629170 { int a, b, c, d; char e, f; E629_00629170(int a_, int b_, int c_, int d_, char e_, char f_) : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {} };
struct N629_00629170 { char unknown_0x00[0xf0]; std::vector<E629_00629170> v; void AddEdgesToTile(int a, int b, int c, int d, char e, char f); };
#pragma code_seg(".text$00629170")
void N629_00629170::AddEdgesToTile(int a, int b, int c, int d, char e, char f)
{
    v.push_back(E629_00629170(a, b, c, d, e, f));
}
#pragma code_seg()
// @place 00626330 ?_M_insert_overflow@?$vector@UE629_00629170@@V?$allocator@UE629_00629170@@@_STL@@@_STL@@IAEXPAUE629_00629170@@ABU3@ABU__false_type@2@I_N@Z
