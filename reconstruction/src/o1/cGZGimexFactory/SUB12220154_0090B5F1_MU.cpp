// flags: o1
// Gimex codec helper: expands an 8-bit palettised image into a 32-bit surface.
#include "gzcom.h"
#include "cIGimexSurface.h"

// source image as the codec reads it: rows of bytes, a palette at +0x28
struct GImage_0090B5F1
{
	int pad[4];
	int rowBytes;      // +0x10
	int rows;          // +0x14
	int bitCount;      // +0x18
	int pad2[3];
	unsigned char palette[256][4];   // +0x28
};

// (Mac name: TranslateGimex8ToGZBuffer32)
#pragma code_seg(".text$0090B5F1")
bool __stdcall GimexExpandPalette_0090B5F1(const GImage_0090B5F1 *img, const unsigned char *src, cIGimexSurface *surf)
{
	int width = img->rowBytes;
	int height = img->rows;
	unsigned pitch = surf->GetStride() >> 2;
	GSurfInfo info;
	surf->GetInfo(&info);
	unsigned *bits = (unsigned *)surf->GetBits();
	bool isArgb = info.format == 9;
	const unsigned char *index = src;
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			const unsigned char *entry = img->palette[*index++];
			bits[y * pitch + x] = isArgb
				? (entry[2] << 16 | entry[1] << 8 | entry[0])
				: (entry[2] << 24 | entry[1] << 16 | entry[0] << 8);
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
