// flags: icl /Od
#include "EAMad.h"
union PixelPair { unsigned char c[4]; int v; };
using namespace nEAMad;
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
