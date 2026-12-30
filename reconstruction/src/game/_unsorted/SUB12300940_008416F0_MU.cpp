// Copies the pixel spans of an RGB555 image into an RGB565 surface; pixels of the key colour are skipped.
struct Surface_008416F0
{
    char *bits;
    int pitch;
    unsigned width, height;
    int field_0x10, field_0x14;
};

// packed end points of a horizontal run: x in the low, y in the high half
struct Span_008416F0
{
    unsigned start, end;
};

struct BlitParams_008416F0
{
    unsigned x, y;
    int stepX, stepY;
    int field_0x10;
    unsigned color;
    unsigned colorKey;
};

struct Channels_008416F0
{
    unsigned red, green, blue;
};

// codegen-only: the target masks in a struct with a constructor, passed by value; known only from the bytes
struct ChannelMasks_008416F0
{
    unsigned red, green, blue;

    ChannelMasks_008416F0(unsigned redMask, unsigned greenMask, unsigned blueMask)
        : red(redMask), green(greenMask), blue(blueMask) {}
};

inline void Unpack555To565_008416F0(unsigned color, Channels_008416F0 &pixel)
{
    pixel.red = (color & 0x7c00) << 1;
    const unsigned green = (color & 0x3e0) << 1; // the sixth bit repeats the top bit
    pixel.green = green + (green >> 5);
    pixel.blue = color; // already in place, the pack step masks it
}

// the mask of green drops the low bits of its shifted copy
// codegen-only: the channels by value, red masked once more; known only from the bytes
inline unsigned Pack565_008416F0(Channels_008416F0 pixel, ChannelMasks_008416F0 masks)
{
    return (pixel.red & masks.red) + (pixel.green & masks.green) + (pixel.blue & masks.blue);
}

inline unsigned Convert555To565_008416F0(unsigned color)
{
    const ChannelMasks_008416F0 masks(0xf800, 0x7e0, 0x1f);
    Channels_008416F0 pixel;
    Unpack555To565_008416F0(color, pixel);
    return Pack565_008416F0(pixel, masks);
}

// codegen-only: the surface by value; known only from the bytes
inline char *GetRow_008416F0(Surface_008416F0 surface, unsigned y)
{
    return surface.bits + surface.pitch * y;
}

#pragma code_seg(".text$008416F0")
void __cdecl FUN_008416F0(const Span_008416F0 *spans, int spanCount, Surface_008416F0 dstSurface, Surface_008416F0 srcSurface, BlitParams_008416F0 params)
{
    do {
        const Span_008416F0 span = *spans++;
        const unsigned x = span.start & 0xffff;
        const unsigned y = span.start >> 16;
        unsigned short *dst = (unsigned short *)GetRow_008416F0(dstSurface, y) + x;
        const unsigned short *src = (const unsigned short *)GetRow_008416F0(srcSurface, y) + x;
        for (unsigned length = span.end - span.start; length; --length) {
            const unsigned color = *src;
            if ((color & 0x7fff) != params.colorKey) {
                *dst = (unsigned short)Convert555To565_008416F0(color);
            }
            ++dst;
            ++src;
        }
    } while (--spanCount);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
