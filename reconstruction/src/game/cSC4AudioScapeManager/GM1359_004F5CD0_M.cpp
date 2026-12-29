//@@block 004F5CD0
typedef unsigned bool undefined;
extern undefined DAT_00b21ae8;

#include <vector>
#include <list>
struct P_004F5CD0 { int a; P_004F5CD0() : a(0) {} };
struct S_004F5CD0 {
    std::vector<int> v0;
    int a, b, c;
    std::vector<int> v18;
    std::list<int> l24, l28;
    std::vector<int> v2c;
    int x38, x3c, x40, x44; P_004F5CD0 x48;
    S_004F5CD0();
};
#pragma code_seg(".text$004F5CD0")
S_004F5CD0::S_004F5CD0()
    : a(*(int *)&DAT_00b21ae8), b(*(int *)&DAT_00b21ae8), c(*(int *)&DAT_00b21ae8)
{
    x38 = 0; x3c = 0; x40 = 0x400; x44 = 0x400;
}
#pragma code_seg()



