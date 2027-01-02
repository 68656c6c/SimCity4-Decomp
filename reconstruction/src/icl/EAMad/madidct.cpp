// flags: icl /Od
#include "EAMad.h"
namespace nEAMad {
static int gIdctTemp[64];
}
using namespace nEAMad;
// AAN factors in 16.16 fixed point and 2^-16
#pragma code_seg(".text$00824F08")
void nEAMad::IdctPass1(int *in, int *out)
{
    int a, b, c, d, e, f, g, h, k;
    if (!(in[1] | in[2] | in[3] | in[4] | in[5] | in[6] | in[7])) {
        out[0] = in[0];
        out[8] = in[0];
        out[16] = in[0];
        out[24] = in[0];
        out[32] = in[0];
        out[40] = in[0];
        out[48] = in[0];
        out[56] = in[0];
    } else {
        a = in[5] - in[3];
        b = in[1] + in[7];
        c = in[1] - in[7];
        d = in[5] + in[3];
        e = b - d;
        d = d + b;
        b = (int)((a + c) * 25080.0 * (1.0/65536));
        a = (int)(a * 35468.0 * (1.0/65536)) + b;
        e = (int)(e * 46341.0 * (1.0/65536));
        c = (int)(c * 85627.0 * (1.0/65536)) - b;
        d = d + c;
        c = c + e;
        e = e + a;
        f = in[0] + in[4];
        g = in[0] - in[4];
        h = (int)((in[2] - in[6]) * 46341.0 * (1.0/65536));
        k = in[2] + in[6] + h;
        b = f - k;
        f = f + k;
        k = g - h;
        g = g + h;
        out[0] = f + d;
        out[8] = g + c;
        out[16] = k + e;
        out[24] = b + a;
        out[32] = b - a;
        out[40] = k - e;
        out[48] = g - c;
        out[56] = f - d;
    }
}
// AAN factors in 16.16 fixed point and 2^-16
#pragma code_seg(".text$00825228")
void nEAMad::IdctPass2(int *in, int *out)
{
    int a, b, c, d, e, f, g, h, k;
    a = in[5] - in[3];
    b = in[1] + in[7];
    c = in[1] - in[7];
    d = in[5] + in[3];
    e = b - d;
    d = d + b;
    b = (int)((a + c) * 25080.0 * (1.0/65536));
    a = (int)(a * 35468.0 * (1.0/65536)) + b;
    e = (int)(e * 46341.0 * (1.0/65536));
    c = (int)(c * 85627.0 * (1.0/65536)) - b;
    d = d + c;
    c = c + e;
    e = e + a;
    f = in[0] + in[4];
    g = in[0] - in[4];
    h = (int)((in[2] - in[6]) * 46341.0 * (1.0/65536));
    k = in[2] + in[6] + h;
    b = f - k;
    f = f + k;
    k = g - h;
    g = g + h;
    out[0] = f + d;
    out[1] = g + c;
    out[2] = k + e;
    out[3] = b + a;
    out[4] = b - a;
    out[5] = k - e;
    out[6] = g - c;
    out[7] = f - d;
}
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
