#include <vector>
void RZSTLFree(void *block);
struct gm1253_J_A { int *p, *f, *e; gm1253_J_A(); gm1253_J_A(const gm1253_J_A &); ~gm1253_J_A() { if (p) RZSTLFree(p); } };
struct gm1253_J_B { int *p, *f, *e; gm1253_J_B(); gm1253_J_B(const gm1253_J_B &); ~gm1253_J_B() { if (p) RZSTLFree(p); } };
struct gm1253_J_E { gm1253_J_A a; gm1253_J_B b; int c; };
template class std::vector<gm1253_J_E>;
// @place 00589380 ?_M_insert_overflow@?$vector@Ugm1253_J_E@@V?$allocator@Ugm1253_J_E@@@_STL@@@_STL@@IAEXPAUgm1253_J_E@@ABU3@ABU__false_type@2@I_N@Z
// @place 005879C0 ??$__uninitialized_fill_n@PAUgm1253_J_E@@IU1@@_STL@@YAPAUgm1253_J_E@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 00588480 ??$__uninitialized_copy@PAUgm1253_J_E@@PAU1@@_STL@@YAPAUgm1253_J_E@@PAU1@00ABU__false_type@0@@Z
