// flags: o1
// Gimex codec: expands an 8-bit palette image to a 16-bit surface (names inferred).
#include <string.h>
#include "cIGimexSurface.h"

struct GImage_0090B49C
{
	int pad[4];
	int width;      // +0x10
	int height;     // +0x14
	int bitCount;   // +0x18
	int pad2[3];
	unsigned char palette[256][4];   // +0x28
};

// (register-argument pixel packers; 0x0090AE31 is reached under two names because cl does not merge the two cases)
unsigned PackRGB565_0090B49C(unsigned char r, unsigned char g, unsigned char b);     // 0x0090AE0E
unsigned PackRGB555_0090B49C(unsigned char r, unsigned char g, unsigned char b);     // 0x0090AE31
unsigned PackARGB4444_0090B49C(unsigned char r, unsigned char g, unsigned char b);   // 0x0090AE54
unsigned PackRGB555B_0090B49C(unsigned char r, unsigned char g, unsigned char b);    // 0x0090AE31 (the same code under another name)

class cClassA2FFB5D3_0090B49C
{
public:
	bool ExpandPal16(const GImage_0090B49C *image, const unsigned char *src, cIGimexSurface *surface);   // 0x0090B49C
};

#pragma code_seg(".text$0090B49C")
bool cClassA2FFB5D3_0090B49C::ExpandPal16(const GImage_0090B49C *image, const unsigned char *src, cIGimexSurface *surface)
{
	unsigned cache[256];   // (the converted colour of each index, bit 31 set while it is unknown)
	memset(cache, 0xff, sizeof(cache));
	int width = image->width;
	int height = image->height;
	unsigned pitch = surface->GetStride() >> 1;
	GSurfInfo info;
	surface->GetInfo(&info);
	unsigned short *bits = reinterpret_cast<unsigned short *>(surface->GetBits());
	const unsigned char *pixel = src;
	for (int y = 0; y < height; y++)
	{
		unsigned short *dst = bits + y * pitch;
		for (int x = 0; x < width; x++)
		{
			unsigned index = *pixel++;
			unsigned *entry = &cache[index];
			if (*entry & 0x80000000)
			{
				switch (info.format)
				{
				case 4:
					*entry = (unsigned short)PackRGB555_0090B49C(image->palette[index][2], image->palette[index][1], image->palette[index][0]);
					break;
				case 5:
					*entry = (unsigned short)PackRGB565_0090B49C(image->palette[index][2], image->palette[index][1], image->palette[index][0]);
					break;
				case 6:
					*entry = (unsigned short)PackRGB555B_0090B49C(image->palette[index][2], image->palette[index][1], image->palette[index][0]);
					break;
				case 7:
					*entry = (unsigned short)PackARGB4444_0090B49C(image->palette[index][2], image->palette[index][1], image->palette[index][0]);
					break;
				}
			}
			*dst++ = (unsigned short)*entry;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
