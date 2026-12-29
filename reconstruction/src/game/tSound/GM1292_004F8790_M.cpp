//@@block 004F8790
int FUN_0090cf54(unsigned);

__forceinline int Buy_004f8790() { int n = FUN_0090cf54(0xc); *(int *)n = n; *(int *)(n + 4) = n; return n; }
#include <list>
extern float g_b21af0;
struct tSound {
    int f00, f04, f08, f0c, f10, f14, f18;
    float f1c, f20, f24, f28;
    int f2c, f30, f34, f38, f3c, f40, f44, f48;
    std::list<int> l4c;
    int f50;
    float f54, f58, f5c;
    tSound();
};
#pragma code_seg(".text$004F8790")
tSound::tSound()
    : f00(0), f04(0), f08(0), f0c(0), f10(0), f14(0), f18(0),
      f1c(1.0f), f20(g_b21af0), f24(g_b21af0), f28(g_b21af0),
      f2c(0), f30(0), f34(0), f38(0), f3c(0), f40(0), f44(0), f48(0),
      f50(0), f54(g_b21af0), f58(g_b21af0), f5c(g_b21af0)
{
}
#pragma code_seg()










