// flags: icl /Od
#include "EAMad.h"
union VlcEntry { int v; short s[2]; };
using namespace nEAMad;
#pragma code_seg(".text$008256E8")
int nEAMad::DecodeBlock()
{
    int *p;
    int i;
    int k;
    VlcEntry e;
    int len;
    gBlock[0] = ((signed char *)&gBitBuffer)[3] * gQuantScale[0];
    SkipBits(8);
    p = &gBlock[1];
    for (i = 0; i < 9; i++) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p += 7;
    }
    k = 1;
    while (1) {
        e.v = gVlcTable[gBitBuffer >> 23];
        len = (unsigned char)e.v;
        if (len > 9) {
            if (!(len & 0x20)) {
                if (!(len & 0x10)) {
                    SkipBits(9);
                    e.v = gVlcTableAfter9[((unsigned char *)&gBitBuffer)[3]];
                    len = (unsigned char)e.v;
                } else {
                    SkipBits(6);
                    e.v = gVlcTableAfter6[((unsigned char *)&gBitBuffer)[3]];
                    len = (unsigned char)e.v;
                }
            } else {
                if (!(len & 0x10)) {
                    SkipBits(6);
                    e.v = gBitBuffer;
                    len = 16;
                } else {
                    SkipBits(2);
                    return k;
                }
            }
        }
        SkipBits(len);
        k += (e.v >> 16) & 0x3f;
        gBlock[gZigZag[k]] = (e.v >> 22) * gQuantScale[gZigZag[k]];
        k++;
    }
}
#pragma code_seg()
