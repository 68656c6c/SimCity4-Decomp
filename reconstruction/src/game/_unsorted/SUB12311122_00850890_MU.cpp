// Copies the pixel spans of an ARGB8888 image into an ARGB4444 surface, blended with a constant alpha; pixels of the key color are skipped.
// packed end points of a horizontal run: x in the low, y in the high half
#include "GZDrawSoftRender.h"

struct BlitParams
{
    unsigned u, v;
    unsigned du, dv;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Span
{
    unsigned start, end;
};

struct Channels
{
    unsigned alpha, red, green, blue;
};

unsigned short Blend4444(unsigned dst, unsigned src, unsigned alpha);

// 8-8-8-8 pixel to 4-4-4-4
// The struct of masks, the second masking and the set upper half were found by trial.
inline unsigned Convert8888To4444(unsigned color)
{
    Channels masks;
    masks.alpha = 0xf000;
    masks.red = 0xf00;
    masks.green = 0xf0;
    masks.blue = 0xf;
    Channels pixel;
    pixel.alpha = (color >> 16) & masks.alpha;
    pixel.red = (color >> 12) & masks.red;
    pixel.green = (color >> 8) & masks.green;
    pixel.blue = (color >> 4) & masks.blue;
    return (pixel.alpha & masks.alpha) + (pixel.red & masks.red) + (pixel.green & masks.green) + (pixel.blue & masks.blue) | 0xffff0000;
}

inline unsigned short *GetPixel(cGZBufferSurfaceDesc surface, unsigned x, unsigned y)
{
    return (unsigned short *)(surface.bits + y * surface.stride) + x;
}

// write position in the target surface
// The pointer is returned in a struct by value: with a plain pointer cl assigns other registers. Found by trial; nothing in the binary
// shows such a type.
struct TargetCursor
{
    unsigned short *pixel;

    TargetCursor(cGZBufferSurfaceDesc surface, unsigned x, unsigned y) { pixel = GetPixel(surface, x, y); }
};

inline TargetCursor GetTarget(cGZBufferSurfaceDesc surface, unsigned x, unsigned y)
{
    return TargetCursor(surface, x, y);
}

#pragma code_seg(".text$00850890")
void __cdecl FUN_00850890(const Span *spans, int spanCount, cGZBufferSurfaceDesc dstSurface, cGZBufferSurfaceDesc srcSurface, BlitParams params)
{
    const unsigned alpha = params.color >> 28;
    do {
        const Span span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        TargetCursor target = GetTarget(dstSurface, x, y);
        const unsigned *src = (const unsigned *)(srcSurface.bits + y * srcSurface.stride) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = *src;
            if ((color & 0xffffff) != params.colorKey) {
                const unsigned dstColor = *target.pixel;
                *target.pixel = Blend4444(dstColor, Convert8888To4444(color), alpha);
            }
            ++target.pixel;
            ++src;
        }
    } while (--spanCount);
}
#pragma code_seg()
