#include <vector>
struct Y_007D0B40 { std::vector<long> a; std::vector<unsigned long> b; std::vector<unsigned int> c; };
struct E_007D0B40 { int a; std::vector<Y_007D0B40> v; };
// @place 007D0B40 ?_M_fill_insert@?$vector@UE_007D0B40@@V?$allocator@UE_007D0B40@@@_STL@@@_STL@@QAEXPAUE_007D0B40@@IABU3@@Z
template class std::vector<E_007D0B40>;
// @place 007D01F0 ??$__uninitialized_fill_n@PAUE_007D0B40@@IU1@@_STL@@YAPAUE_007D0B40@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 007D0A50 ?_M_insert_overflow@?$vector@UE_007D0B40@@V?$allocator@UE_007D0B40@@@_STL@@@_STL@@IAEXPAUE_007D0B40@@ABU3@ABU__false_type@2@I_N@Z
// @place 007D0470 ??$__uninitialized_copy@PAUE_007D0B40@@PAU1@@_STL@@YAPAUE_007D0B40@@PAU1@00ABU__false_type@0@@Z
