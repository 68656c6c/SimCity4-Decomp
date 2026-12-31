#include <vector>
struct A27D0 { char unknown_0x00[0x2c]; short rc; };
struct B27D0 { char unknown_0x00[0xc]; short rc; };
struct C27D0 { short rc; };
struct RA27D0 { A27D0 *p; RA27D0(const RA27D0 &o) : p(o.p) { if (p) ++p->rc; } };
struct RB27D0 { B27D0 *p; RB27D0(const RB27D0 &o) : p(o.p) { if (p) ++p->rc; } };
struct RC27D0 { C27D0 *p; RC27D0(const RC27D0 &o) : p(o.p) { if (p) ++p->rc; } };
struct E27D0 {
    RA27D0 a; RB27D0 b; RC27D0 c;
    ~E27D0();
};
typedef std::vector<E27D0> V27D0;
template void V27D0::_M_insert_overflow(E27D0 *, const E27D0 &, const std::__false_type &, V27D0::size_type, bool);
// @place 008027D0 ?_M_insert_overflow@?$vector@UE27D0@@V?$allocator@UE27D0@@@_STL@@@_STL@@IAEXPAUE27D0@@ABU3@ABU__false_type@2@I_N@Z
// @place 00802450 ??$__uninitialized_copy@PAUE27D0@@PAU1@@_STL@@YAPAUE27D0@@PAU1@00ABU__false_type@0@@Z
// @place 008024A0 ??$__uninitialized_fill_n@PAUE27D0@@IU1@@_STL@@YAPAUE27D0@@PAU1@IABU1@ABU__false_type@0@@Z
