// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$008246C8")
void nEAMad::StartFrame(unsigned short *src, int p2, int q)
{
    int i;
    if (!gTablesBuilt)
        BuildTables();
    gBitBuffer = (src[0] << 16) | src[1];
    gBitCount = 32;
    gBitStream = src + 2;
    gHasMotion = p2;
    gQuantScale[0] = (int)((double)(gDefaultIntraMatrix[0] << 15) * (double)gAanScales[0] * gAanScaleUnit);
    for (i = 1; i < 64; i++)
        gQuantScale[i] = (int)((double)(q * gDefaultIntraMatrix[i] << 12) * (double)gAanScales[i] * gAanScaleUnit);
}
#pragma code_seg()
