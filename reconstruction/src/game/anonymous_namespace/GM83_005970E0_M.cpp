#include "cParseError.h"
struct A20_83_005970E0 { char b[0x14]; };
struct Args83_005970E0 { A20_83_005970E0 *b, *e; };
extern char DAT_00a9fef0[];
void __cdecl F_0067BC70_83(A20_83_005970E0 *);
struct Cmd83_005970E0 { void Parse(Args83_005970E0 *a, void *ctx); };
#pragma code_seg(".text$005970E0")
void Cmd83_005970E0::Parse(Args83_005970E0 *a, void *ctx)
{
    A20_83_005970E0 *p = a->b;
    if ((unsigned)(a->e - p) <= 1) {
        throw nSCRes::cParseError(DAT_00a9fef0);
    }
    F_0067BC70_83(p + 1);
}
#pragma code_seg()
