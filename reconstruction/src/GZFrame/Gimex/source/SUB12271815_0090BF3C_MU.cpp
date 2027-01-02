// flags: o1
// Gimex codec: writes a 32-bit image into a 4444 surface with error diffusion. The surface and image types are as in F170_gimexpix.cpp;
// the caller is 0x0090C1D4 (TranslateGimexToGZBuffer there). Mac name: cGZGimexFactory::TranslateGimex24ToGZBufferARGB4444Dither.
// The local `offset` has support in the binary: the channel indices 1, 2, 3 are loaded as constants into a register
// (0x0090C050, 0x0090C06C, 0x0090C082); with src[x * 4 + n] or a pixel pointer they become displacements (0.66).
#include <algorithm>
#include <vector>
#include "cIGimexSurface.h"

struct GImage_0090BF3C
{
	int pad[4];
	int width;      // +0x10
	int height;     // +0x14
	int bitCount;   // +0x18
};

void RZFillDwords_0090BF3C(void *dst, unsigned value, unsigned count);   // 0x00910003

// the game's resize(n) stays a call; the one in the build's header is expanded
class cErrorRow_0090BF3C : public std::vector<unsigned>
{
public:
	void resize(unsigned n);   // 0x00423DB0
};

class cClassA2FFB5D3_0090BF3C
{
public:
	char pad_0x00[0x18];
	unsigned field18;    // +0x18, the caller dithers when it is 1
	bool field1C;        // +0x1C, and this is set
	char pad_0x1d[0x2c - 0x1d];
	cErrorRow_0090BF3C errors;    // +0x2C, two rows with a spare entry at each end

	bool TranslateGimex24ToGZBufferARGB4444Dither(const GImage_0090BF3C *image, const char *pixels, cIGimexSurface *surf);
};

#pragma code_seg(".text$0090BF3C")
bool cClassA2FFB5D3_0090BF3C::TranslateGimex24ToGZBufferARGB4444Dither(const GImage_0090BF3C *image, const char *pixels, cIGimexSurface *surf)
{
	int width = image->width;
	int height = image->height;
	const unsigned char *src = (const unsigned char *)pixels;
	int pitch = image->bitCount / 8 * width;
	unsigned short *dst = (unsigned short *)surf->GetBits();
	unsigned stride = surf->GetStride() / 2;
	errors.resize(width * 2 + 4);
	unsigned *cur = &errors[1];
	unsigned *next = cur + width + 2;
	RZFillDwords_0090BF3C(cur, 0x48484848, width);
	RZFillDwords_0090BF3C(next, 0, width);
	int step = 1;
	int first = 0;
	int end = width;
	for (int y = 0; y < height; ++y)
	{
		unsigned error = src[first * 4] & 0x0f0f0f0f;
		cur[first] += error * 7;
		next[first] += error;
		int x;
		for (x = first; x != end; x += step)
		{
			int offset = x * 4;
			unsigned e = cur[x];
			int c0 = src[offset] + ((e >> 4) & 15) - 8;
			e >>= 8;
			int c1 = src[offset + 1] + ((e >> 4) & 15) - 8;
			e >>= 8;
			int c2 = src[offset + 2] + ((e >> 4) & 15) - 8;
			e >>= 8;
			int c3 = src[offset + 3] + ((e >> 4) & 15) - 8;
			if ((unsigned)c0 > 255)
				c0 = ~(c0 >> 31) & 255;
			if ((unsigned)c1 > 255)
				c1 = ~(c1 >> 31) & 255;
			if ((unsigned)c2 > 255)
				c2 = ~(c2 >> 31) & 255;
			if ((unsigned)c3 > 255)
				c3 = ~(c3 >> 31) & 255;
			dst[x] = (unsigned short)(((c3 & 0xf0) << 8) | ((c2 & 0xf0) << 4) | (c1 & 0xf0) | (c0 >> 4));
			error = ((((((c3 & 15) << 8) | (c2 & 15)) << 8) | (c1 & 15)) << 8) | (c0 & 15);
			cur[x + step] += error * 7;
			next[x + step] = error;
			next[x] += error * 5;
			next[x - step] += error * 3;
		}
		next[x - step] += error * 3;
		src += pitch;
		dst += stride;
		std::swap(cur, next);
		step = -step;
		std::swap(first, end);
		first += step;
		end += step;
	}
	return true;
}
#pragma code_seg()
