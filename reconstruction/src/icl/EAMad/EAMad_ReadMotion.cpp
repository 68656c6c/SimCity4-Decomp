// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$00824388")
int nEAMad::ReadMotion()
{
    int v = gMotionVlcTable[gBitBuffer >> 26];
    SkipBits((unsigned char)v);
    return v >> 22;
}
#pragma code_seg()
