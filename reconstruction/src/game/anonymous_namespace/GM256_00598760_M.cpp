#include "cParseError.h"
struct A20_00598760 { char b[0x14]; };
struct Args_00598760 { A20_00598760 *b, *e; };
extern char DAT_00a9fef0[];
float __cdecl F_0067BBA0(A20_00598760 *);
struct Cmd_00598760 { void Parse(Args_00598760 *a, float *ctx); };
#pragma code_seg(".text$00598760")
void Cmd_00598760::Parse(Args_00598760 *a, float *ctx)
{
    A20_00598760 *p = a->b;
    if ((unsigned)(a->e - p) <= 1) {
        throw nSCRes::cParseError(DAT_00a9fef0);
    }
    ctx[0x3f8 / 4] = F_0067BBA0(p + 1);
}
#pragma code_seg()
