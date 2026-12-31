#include "cParseError.h"
struct A20_00597C60 { char b[0x14]; };
struct Args_00597C60 { A20_00597C60 *b, *e; };
extern char DAT_00a9fef0[];
float __cdecl F_0067BBA0(A20_00597C60 *);
struct Cmd_00597C60 { void Parse(Args_00597C60 *a, float *ctx); };
#pragma code_seg(".text$00597C60")
void Cmd_00597C60::Parse(Args_00597C60 *a, float *ctx)
{
    A20_00597C60 *p = a->b;
    if ((unsigned)(a->e - p) <= 1) {
        throw nSCRes::cParseError(DAT_00a9fef0);
    }
    ctx[0x1cc / 4] = F_0067BBA0(p + 1);
}
#pragma code_seg()
