// flags: icl /Od
#include "EAMad.h"
namespace nEAMad {
// shared with the other modules (which of the three defined them is not known)
unsigned short *gBitStream;
unsigned int gBitBuffer;
int gBitCount;
}
using namespace nEAMad;
union VlcEntry { int v; short s[2]; };
union PixelPair { unsigned char c[4]; int v; };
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
#pragma code_seg(".text$00825888")
void nEAMad::PackPixels(int *p, int *q, int *out)
{
    PixelPair px;
    px.c[3] = gClampTable[(unsigned char)(p[0] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[1] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[0] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[64] >> 16)];
    out[0] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[2] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[3] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[1] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[65] >> 16)];
    out[1] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[4] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[5] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[2] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[66] >> 16)];
    out[2] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[6] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[7] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[3] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[67] >> 16)];
    out[3] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[8] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[9] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[4] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[68] >> 16)];
    out[4] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[10] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[11] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[5] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[69] >> 16)];
    out[5] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[12] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[13] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[6] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[70] >> 16)];
    out[6] = px.v;
    px.c[3] = gClampTable[(unsigned char)(p[14] >> 16)];
    px.c[2] = gClampTable[(unsigned char)(p[15] >> 16)];
    px.c[1] = gClampTable[(unsigned char)(q[7] >> 16)];
    px.c[0] = gClampTable[(unsigned char)(q[71] >> 16)];
    out[7] = px.v;
}
#pragma code_seg()
