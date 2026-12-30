// Copies the pixel spans of a scaled RGB555 image into an RGB565 surface;
// pixels of the key colour are skipped.
struct Surface_00841B20
{
    char *bits;
    int pitch;
    unsigned width, height;
    int field_0x10, field_0x14;
};

// packed end points of a horizontal run: x in the low, y in the high half
struct Span_00841B20
{
    unsigned start, end;
};

struct BlitParams_00841B20
{
    unsigned x, y;
    int stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels_00841B20
{
    unsigned red, green, blue;
};

inline void Unpack555To565_00841B20(unsigned color, Channels_00841B20 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1;
    pixel.green = green + (green >> 5);
    pixel.blue = color;
}

// codegen-only: red is masked a second time here; known only from the bytes
inline unsigned Pack565_00841B20(Channels_00841B20 pixel)
{
    return (pixel.red & 0xf800) + (pixel.green & 0x7e0) + (pixel.blue & 0x1f);
}

inline unsigned Convert555To565_00841B20(unsigned color)
{
    Channels_00841B20 pixel;
    Unpack555To565_00841B20(color, pixel);
    return Pack565_00841B20(pixel);
}

inline char *GetRow_00841B20(Surface_00841B20 surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$00841B20")
void __cdecl FUN_00841B20(const Span_00841B20 *spans, int spanCount, Surface_00841B20 dstSurface, Surface_00841B20 srcSurface, BlitParams_00841B20 params)
{
    do {
        const Span_00841B20 span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow_00841B20(dstSurface, y) + x;
        const unsigned short *srcRow = (const unsigned short *)GetRow_00841B20(srcSurface, (y * params.stepY + params.y) >> 16);
        unsigned column = x * params.stepX + params.x;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = srcRow[column >> 16];
            if ((color & 0x7fff) != params.colorKey) {
                *dst = (unsigned short)Convert555To565_00841B20(color);
            }
            ++dst;
            column += params.stepX;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
