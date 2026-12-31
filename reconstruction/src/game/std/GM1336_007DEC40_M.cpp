#include <vector>
void RZSTLFree(void *block);
struct W1336A_007DEC40 { int *b, *e, *c;
    W1336A_007DEC40();
    W1336A_007DEC40(const W1336A_007DEC40 &o);
    W1336A_007DEC40 &operator=(const W1336A_007DEC40 &o);
    ~W1336A_007DEC40() { if (b) RZSTLFree(b); } };
struct W1336B_007DEC40 { int *b, *e, *c;
    W1336B_007DEC40();
    W1336B_007DEC40(const W1336B_007DEC40 &o);
    W1336B_007DEC40 &operator=(const W1336B_007DEC40 &o);
    ~W1336B_007DEC40() { if (b) RZSTLFree(b); } };
struct W1336E_007DEC40 { int k; W1336A_007DEC40 a; W1336B_007DEC40 b; int z;
    W1336E_007DEC40();
    W1336E_007DEC40(const W1336E_007DEC40 &o);
    W1336E_007DEC40 &operator=(const W1336E_007DEC40 &o); };
template class std::vector<W1336E_007DEC40>;
// @place 007DEC40 ?_M_fill_insert@?$vector@UW1336E_007DEC40@@V?$allocator@UW1336E_007DEC40@@@_STL@@@_STL@@QAEXPAUW1336E_007DEC40@@IABU3@@Z
#pragma code_seg(".text$007DEC40")
#pragma code_seg()
// @place 007DE110 ??$uninitialized_fill_n@PAUW1336E_007DEC40@@IU1@@_STL@@YAPAUW1336E_007DEC40@@PAU1@IABU1@@Z
// @place 007EFEE0 ??$__uninitialized_copy@PAUW1336E_007DEC40@@PAU1@@_STL@@YAPAUW1336E_007DEC40@@PAU1@00ABU__false_type@0@@Z
