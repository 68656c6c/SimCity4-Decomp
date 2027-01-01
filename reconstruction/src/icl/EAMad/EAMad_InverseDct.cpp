// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$008254A8")
void nEAMad::InverseDct(int *out, int stride)
{
    IdctPass1(&gBlock[0], &gIdctTemp[0]);
    IdctPass1(&gBlock[8], &gIdctTemp[1]);
    IdctPass1(&gBlock[16], &gIdctTemp[2]);
    IdctPass1(&gBlock[24], &gIdctTemp[3]);
    IdctPass1(&gBlock[32], &gIdctTemp[4]);
    IdctPass1(&gBlock[40], &gIdctTemp[5]);
    IdctPass1(&gBlock[48], &gIdctTemp[6]);
    IdctPass1(&gBlock[56], &gIdctTemp[7]);
    IdctPass2(&gIdctTemp[0], out);
    IdctPass2(&gIdctTemp[8], out + stride);
    IdctPass2(&gIdctTemp[16], out + 2 * stride);
    IdctPass2(&gIdctTemp[24], out + 3 * stride);
    IdctPass2(&gIdctTemp[32], out + 4 * stride);
    IdctPass2(&gIdctTemp[40], out + 5 * stride);
    IdctPass2(&gIdctTemp[48], out + 6 * stride);
    IdctPass2(&gIdctTemp[56], out + 7 * stride);
}
#pragma code_seg()
