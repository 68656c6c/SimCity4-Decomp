// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$008243B8")
void nEAMad::FillBlock(int *p, int stride)
{
    int i;
    for (i = 0; i < 8; i++) {
        p[0] = gBlock[0];
        p[1] = gBlock[0];
        p[2] = gBlock[0];
        p[3] = gBlock[0];
        p[4] = gBlock[0];
        p[5] = gBlock[0];
        p[6] = gBlock[0];
        p[7] = gBlock[0];
        p += stride;
    }
}
#pragma code_seg()
