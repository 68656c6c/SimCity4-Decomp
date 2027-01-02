// flags: icl /Od
#include "EAMad.h"
namespace nEAMad {
// shared with the other modules (which of the three defined them is not known)
int gBlock[64];
int gQuantScale[64];
unsigned char gClampTable[256];
int gVlcTable[512];
int gVlcTableAfter9[256];
int gVlcTableAfter6[256];
int gMotionVlcTable[64];
}
namespace nEAMad {
static int gTablesBuilt; static int gHasMotion; static int gLumaPixels[256]; static int gCbPixels[64]; static int gCrPixels[64];
}
using namespace nEAMad;
#pragma code_seg(".text$00823F78")
void nEAMad::BuildTables()
{
    int i, v, len, entry, start, count, j;
    for (i = -128; i < 127; i++) {
        v = i;
        if (v < -64)
            v = -64;
        else if (v > 63)
            v = 63;
        gClampTable[(unsigned char)i] = (unsigned char)(v + 64);
    }
    gVlcTable[0] = 15;
    for (i = 1; i < 8; i++)
        gVlcTable[i] = 0x1f;
    for (i = 0; i < 8; i++)
        gVlcTable[i + 8] = 0x2f;
    for (i = 0; i < 128; i++)
        gVlcTable[i + 256] = 0x3f;
    for (i = 1; i < 0x5f; i++) {
        len = gVlcCodes1[i * 4];
        v = gVlcCodes1[i * 4 + 1];
        entry = gVlcCodes1[i * 4 + 3];
        if (entry & 0xfc00) {
            start = entry >> 7;
            count = 1 << (9 - len);
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | len;
            for (j = 0; j < count; j++)
                gVlcTable[start + j] = v;
        } else {
            start = entry >> 2;
            count = 1 << (8 - (len - 6));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 6);
            for (j = 0; j < count; j++)
                gVlcTableAfter6[start + j] = v;
        }
    }
    for (i = 0; i < 128; i++) {
        len = gVlcCodes2[i * 4] + 8;
        v = gVlcCodes2[i * 4 + 1];
        entry = gVlcCodes2[i * 4 + 3];
        if (!(entry & 0x8000)) {
            start = entry >> 7;
            count = 1 << (8 - (len - 9));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 9);
            for (j = 0; j < count; j++)
                gVlcTableAfter9[start + j] = v;
        } else {
            start = entry >> 10;
            count = 1 << (8 - (len - 6));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 6);
            for (j = 0; j < count; j++)
                gVlcTableAfter6[start + j] = v;
        }
    }
    for (i = 0; i < 32; i++)
        gMotionVlcTable[i] = 1;
    for (i = 0; i < 16; i++)
        gMotionVlcTable[i + 32] = ((i + 1) << 22) | 6;
    for (i = 0; i < 16; i++)
        gMotionVlcTable[i + 48] = ((i - 16) << 22) | 6;
    gTablesBuilt = 1;
}
#pragma code_seg(".text$00824388")
int nEAMad::ReadMotion()
{
    int v = gMotionVlcTable[gBitBuffer >> 26];
    SkipBits((unsigned char)v);
    return v >> 22;
}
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
#pragma code_seg(".text$00824448")
void nEAMad::CompensateLuma(int base, int flag, int stride, int dst, int add)
{
    int i;
    unsigned char *s = (unsigned char *)base;
    unsigned char *d = (unsigned char *)dst;
    stride <<= 2;
    if (flag) {
        for (i = 0; i < 8; i++) {
            d[2] = s[2] + add;
            d[6] = s[7] + add;
            d[0xa] = s[6] + add;
            d[0xe] = s[0xb] + add;
            d[0x12] = s[0xa] + add;
            d[0x16] = s[0xf] + add;
            d[0x1a] = s[0xe] + add;
            d[0x1e] = s[0x13] + add;
            s += stride;
            d += 0x40;
        }
    } else {
        for (i = 0; i < 8; i++) {
            d[2] = s[3] + add;
            d[6] = s[2] + add;
            d[0xa] = s[7] + add;
            d[0xe] = s[6] + add;
            d[0x12] = s[0xb] + add;
            d[0x16] = s[0xa] + add;
            d[0x1a] = s[0xf] + add;
            d[0x1e] = s[0xe] + add;
            s += stride;
            d += 0x40;
        }
    }
}
#pragma code_seg(".text$008245E8")
void nEAMad::CompensateChroma(int base, int off, int stride, int dst, int add)
{
    int i;
    unsigned char *s = (unsigned char *)(base + off);
    unsigned char *d = (unsigned char *)dst;
    stride <<= 3;
    for (i = 0; i < 8; i++) {
        d[2] = s[0] + add;
        d[6] = s[4] + add;
        d[0xa] = s[8] + add;
        d[0xe] = s[0xc] + add;
        d[0x12] = s[0x10] + add;
        d[0x16] = s[0x14] + add;
        d[0x1a] = s[0x18] + add;
        d[0x1e] = s[0x1c] + add;
        s += stride;
        d += 0x20;
    }
}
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
    gQuantScale[0] = (int)((double)(gDefaultIntraMatrix[0] << 15) * (double)gAanScales[0] * (1.0/65536));
    for (i = 1; i < 64; i++)
        gQuantScale[i] = (int)((double)(q * gDefaultIntraMatrix[i] << 12) * (double)gAanScales[i] * (1.0/65536));
}
#pragma code_seg(".text$008247E8")
void nEAMad::DecodeMacroblock(int *src, int *dst, int stride)
{
    int half;
    int mask;
    int mx;
    int my;
    int d;
    int r;
    half = 0;
    stride >>= 1;
    if (!gHasMotion) {
        mask = 0;
    } else if (!(gBitBuffer & 0xc0000000)) {
        mask = 0;
        SkipBits(2);
    } else {
        if (gBitBuffer & 0x80000000) {
            mask = 0x3ff;
            SkipBits(1);
        } else {
            mask = ((unsigned char *)&gBitBuffer)[3];
            SkipBits(8);
        }
        mx = ReadMotion();
        my = ReadMotion();
        src += my * stride + (mx >> 1);
        half = mx & 1;
    }
    if (!(mask & 1)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gLumaPixels, 16);
        else InverseDct(gLumaPixels, 16);
    } else {
        d = ReadMotion() - 64;
        CompensateLuma((int)src, half, stride, (int)gLumaPixels, d);
    }
    if (!(mask & 2)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gLumaPixels + 8, 16);
        else InverseDct(gLumaPixels + 8, 16);
    } else {
        d = ReadMotion() - 64;
        CompensateLuma((int)(src + 4), half, stride, (int)(gLumaPixels + 8), d);
    }
    if (!(mask & 4)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gLumaPixels + 128, 16);
        else InverseDct(gLumaPixels + 128, 16);
    } else {
        d = ReadMotion() - 64;
        CompensateLuma((int)(src + stride * 8), half, stride, (int)(gLumaPixels + 128), d);
    }
    if (!(mask & 8)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gLumaPixels + 136, 16);
        else InverseDct(gLumaPixels + 136, 16);
    } else {
        d = ReadMotion() - 64;
        CompensateLuma((int)(src + stride * 8 + 4), half, stride, (int)(gLumaPixels + 136), d);
    }
    if (!(mask & 0x10)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gCbPixels, 8);
        else InverseDct(gCbPixels, 8);
    } else {
        d = ReadMotion() - 64;
        CompensateChroma((int)src, 1, stride, (int)gCbPixels, d);
    }
    if (!(mask & 0x20)) {
        r = DecodeBlock();
        if (r == 1) FillBlock(gCrPixels, 8);
        else InverseDct(gCrPixels, 8);
    } else {
        d = ReadMotion() - 64;
        CompensateChroma((int)src, 0, stride, (int)gCrPixels, d);
    }
    PackPixels(gLumaPixels, gCbPixels, dst); dst += stride;
    PackPixels(gLumaPixels + 16, gCbPixels, dst); dst += stride;
    PackPixels(gLumaPixels + 32, gCbPixels + 8, dst); dst += stride;
    PackPixels(gLumaPixels + 48, gCbPixels + 8, dst); dst += stride;
    PackPixels(gLumaPixels + 64, gCbPixels + 16, dst); dst += stride;
    PackPixels(gLumaPixels + 80, gCbPixels + 16, dst); dst += stride;
    PackPixels(gLumaPixels + 96, gCbPixels + 24, dst); dst += stride;
    PackPixels(gLumaPixels + 112, gCbPixels + 24, dst); dst += stride;
    PackPixels(gLumaPixels + 128, gCbPixels + 32, dst); dst += stride;
    PackPixels(gLumaPixels + 144, gCbPixels + 32, dst); dst += stride;
    PackPixels(gLumaPixels + 160, gCbPixels + 40, dst); dst += stride;
    PackPixels(gLumaPixels + 176, gCbPixels + 40, dst); dst += stride;
    PackPixels(gLumaPixels + 192, gCbPixels + 48, dst); dst += stride;
    PackPixels(gLumaPixels + 208, gCbPixels + 48, dst); dst += stride;
    PackPixels(gLumaPixels + 224, gCbPixels + 56, dst); dst += stride;
    PackPixels(gLumaPixels + 240, gCbPixels + 56, dst);
}
#pragma code_seg()
