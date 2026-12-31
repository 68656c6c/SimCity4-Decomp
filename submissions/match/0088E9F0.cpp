// Pixel format converter for a rectangle, last row first, of the Direct3D 7 driver (nSGLDX7, names inferred): 8888 (32 bit) to 4444, red and blue swapped.
// Both formats are described by mask, shift and size of each channel, and one helper moves a channel; all of it folds to constants.
// Inferred: the format objects leave no trace here, and the case of a wider target is never used by these two formats. Support: the same
// text with other formats gives the exact code of the ten converters of the family that only cut channels down (0088D580, 0088D820,
// 0088D9D0, 0088DAE0, 0088E0B0, 0088E250, 0088E340, 0088E5C0, 0088E770, 0088E900). It is not exact for those that widen a channel.
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
namespace nSGLDX7
{
// where one channel lies in a pixel
struct sChannelFormat_0088E9F0
{
	sChannelFormat_0088E9F0(uint32_t mask, uint32_t shift, uint32_t bits) : mask(mask), shift(shift), bits(bits) {}
	uint32_t mask, shift, bits;
};

struct sPixelFormat_0088E9F0
{
	sPixelFormat_0088E9F0(uint32_t aMask, uint32_t aShift, uint32_t aBits, uint32_t rMask, uint32_t rShift, uint32_t rBits,
		uint32_t gMask, uint32_t gShift, uint32_t gBits, uint32_t bMask, uint32_t bShift, uint32_t bBits)
		: a(aMask, aShift, aBits), r(rMask, rShift, rBits), g(gMask, gShift, gBits), b(bMask, bShift, bBits) {}
	sChannelFormat_0088E9F0 a, r, g, b;
};

struct sChannels_0088E9F0 { uint32_t a, r, g, b; };   // the channels of one pixel, at their place in the target format

// Moves one channel to its place in the target format.
inline void MoveChannel_0088E9F0(uint32_t &out, uint32_t pixel, const sChannelFormat_0088E9F0 &from, const sChannelFormat_0088E9F0 &to)
{
	if (from.bits == 0 || to.bits == 0)
		out = to.mask;   // opaque without a source alpha
	else if (from.bits >= to.bits)
		out = ((pixel & from.mask) >> (from.shift + from.bits - to.bits)) << to.shift;
	else
	{
		out = ((pixel & from.mask) >> from.shift) << (to.shift + to.bits - from.bits);
		out += out >> from.bits;   // the top bits fill the missing low bits
	}
}

extern bool gFirst8888BGRTo4444_0088E9F0;   // 0x00B13415

#pragma code_seg(".text$0088E9F0")
void Convert8888BGRTo4444_0088E9F0(uint8_t *dst, const uint8_t *src, int dstStride, int srcStride, int width, int height)
{
	sPixelFormat_0088E9F0 from(0xff000000, 24, 8, 0xff, 0, 8, 0xff00, 8, 8, 0xff0000, 16, 8);
	sPixelFormat_0088E9F0 to(0xf000, 12, 4, 0xf00, 8, 4, 0xf0, 4, 4, 0xf, 0, 4);

	if (gFirst8888BGRTo4444_0088E9F0)
		gFirst8888BGRTo4444_0088E9F0 = false;
	while (height--)
	{
		const uint32_t *s = (const uint32_t *)(src + height * srcStride);
		uint16_t *d = (uint16_t *)(dst + height * dstStride);
		for (int x = width; x; x--)
		{
			uint32_t v = *s;
			sChannels_0088E9F0 p;
			MoveChannel_0088E9F0(p.a, v, from.a, to.a);
			MoveChannel_0088E9F0(p.r, v, from.r, to.r);
			MoveChannel_0088E9F0(p.g, v, from.g, to.g);
			MoveChannel_0088E9F0(p.b, v, from.b, to.b);
			*d = (uint16_t)((p.a & to.a.mask) + (p.r & to.r.mask) + (p.g & to.g.mask) + (p.b & to.b.mask));
			d++;
			s++;
		}
	}
}
#pragma code_seg()
}
// submitted: noratheexplora; model Claude Opus 5.6
