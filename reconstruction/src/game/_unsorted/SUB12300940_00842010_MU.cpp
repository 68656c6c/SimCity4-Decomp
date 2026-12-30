// Fills pixel spans of an RGB565 surface with an RGB555 image that repeats in both directions; pixels of the key colour are skipped.
struct Surface_00842010
{
    char *bits;
    int pitch;
    unsigned width, height;
    int field_0x10, field_0x14;
};

// packed end points of a horizontal run: x in the low, y in the high half
struct Span_00842010
{
    unsigned start, end;
};

struct BlitParams_00842010
{
    unsigned x, y;
    int stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels_00842010
{
    unsigned red, green, blue;
};

inline void Unpack555To565_00842010(unsigned color, Channels_00842010 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565_00842010(Channels_00842010 pixel)
{
    return (pixel.red & 0xf800) + (pixel.green & 0x7e0) + (pixel.blue & 0x1f);
}

inline unsigned Convert555To565_00842010(unsigned color)
{
    Channels_00842010 pixel;
    Unpack555To565_00842010(color, pixel);
    return Pack565_00842010(pixel);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow_00842010(Surface_00842010 surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$00842010")
void __cdecl FUN_00842010(const Span_00842010 *spans, int spanCount, Surface_00842010 dstSurface, Surface_00842010 srcSurface, BlitParams_00842010 params)
{
    do {
        const Span_00842010 span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00842010(dstSurface, y) + x;
        unsigned column = (x + params.x) % srcSurface.width;
        const unsigned srcY = (y + params.y) % srcSurface.height;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00842010(srcSurface, srcY);
        const unsigned short *src = srcRow + column;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = *src;
            if ((color & 0x7fff) != params.colorKey) {
                *dst = (unsigned short)Convert555To565_00842010(color);
            }
            ++dst;
            ++src;
            if (++column >= srcSurface.width) {
                column = 0;
                src = srcRow;
            }
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
