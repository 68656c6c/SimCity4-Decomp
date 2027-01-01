// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$00825688")
void nEAMad::SkipBits(int n)
{
    gBitBuffer <<= n;
    gBitCount -= n;
    if (gBitCount < 16) {
        gBitBuffer |= *gBitStream << (16 - gBitCount);
        gBitCount += 16;
        gBitStream++;
    }
}
#pragma code_seg()
