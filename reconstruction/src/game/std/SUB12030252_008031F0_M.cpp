#include <vector>
struct O_008031F0 { char unknown_0x00[0x2c]; unsigned short rc; };
struct E_008031F0 {
    O_008031F0 *p;
    E_008031F0() : p(0) {}
    E_008031F0(const E_008031F0 &o) { p = o.p; if (p) p->rc++; }
    E_008031F0 &operator=(const E_008031F0 &o);
    ~E_008031F0();
};
template void std::vector<E_008031F0>::_M_fill_insert(E_008031F0 *, unsigned, const E_008031F0 &);
// @place 008031F0 ?_M_fill_insert@?$vector@UE_008031F0@@V?$allocator@UE_008031F0@@@_STL@@@_STL@@QAEXPAUE_008031F0@@IABU3@@Z
// @place 0050BA20 ??$__uninitialized_copy@PAUE_008031F0@@PAU1@@_STL@@YAPAUE_008031F0@@PAU1@00ABU__false_type@0@@Z
