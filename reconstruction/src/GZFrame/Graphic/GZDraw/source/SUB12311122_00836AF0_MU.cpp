// Copies spans of a 5-6-5 surface into a 1-5-5-5 surface.
// packed end points of a horizontal run: x in the low, y in the high half
#include "GZDrawSoftRender.h"

struct Span
{
    unsigned start, end;
};

// Reads the span through a helper function: found by trial.
inline Span NextSpan(const Span *&spans)
{
    return *spans++;
}

struct ChannelBits
{
    unsigned red, green, blue;
};

// 5-6-5 pixel to 1-5-5-5 with the alpha bit set
// The repeated masks and the sum kept in green were found by trial.
inline unsigned Convert565To1555(unsigned color)
{
    ChannelBits bits;
    const unsigned shifted = color >> 1;
    bits.red = shifted & 0x7c00;
    bits.green = shifted & 0x3e0;
    bits.blue = color;
    bits.green &= 0x3e0;
    bits.green += bits.red & 0x7c00;
    bits.blue &= 0x1f;
    return bits.green + bits.blue + 0x8000;
}

#pragma code_seg(".text$00836AF0")
void __cdecl FUN_00836af0(const Span *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface)
{
    do {
        const Span span = NextSpan(spans);
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)(dstSurface.bits + dstSurface.stride * y) + x;
        const unsigned short *src = (const unsigned short *)(srcSurface.bits + srcSurface.stride * y) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            *dst = (unsigned short)Convert565To1555(*src);
            ++dst;
            ++src;
        }
    } while (--spanCount);
}
#pragma code_seg()
