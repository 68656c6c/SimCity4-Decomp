#include "cParseError.h"
struct Arg67 { char d[0x14]; };
struct Vec67 { Arg67* b; Arg67* e; };
#pragma code_seg(".text$006771C0")
void __stdcall FUN_006771c0(Vec67* args, void* ctx)
{
    volatile int z;
    z = 0;
    if (args->e - args->b != 2) {
        throw nSCRes::cParseError("wrong number of arguments");
    }
}
#pragma code_seg()
