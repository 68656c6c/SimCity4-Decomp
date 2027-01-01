// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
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
