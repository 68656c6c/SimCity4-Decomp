#include <vector>
struct Obj5A4 { void AddRef(); void Release(); };   // 0x5AF940, 0x5B1C80
struct RP5A4 {
    Obj5A4 *p;
    RP5A4(const RP5A4 &o) : p(o.p) { if (p) p->AddRef(); }
    ~RP5A4() { if (p) p->Release(); }
    RP5A4 &operator=(const RP5A4 &o);
};
typedef std::vector<RP5A4> V5A4;
template void V5A4::_M_fill_insert(V5A4::iterator, V5A4::size_type, const RP5A4 &);
// @place 005A4820 ?_M_fill_insert@?$vector@URP5A4@@V?$allocator@URP5A4@@@_STL@@@_STL@@QAEXPAURP5A4@@IABU3@@Z
// @place 00588190 ?_M_insert_overflow@?$vector@URP5A4@@V?$allocator@URP5A4@@@_STL@@@_STL@@IAEXPAURP5A4@@ABU3@ABU__false_type@2@I_N@Z
// @place 00586C30 ??$uninitialized_fill_n@PAURP5A4@@IU1@@_STL@@YAPAURP5A4@@PAU1@IABU1@@Z
// @place 00586BF0 ??$__uninitialized_copy@PAURP5A4@@PAU1@@_STL@@YAPAURP5A4@@PAU1@00ABU__false_type@0@@Z
