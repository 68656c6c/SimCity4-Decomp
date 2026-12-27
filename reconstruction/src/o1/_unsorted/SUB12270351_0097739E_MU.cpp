// flags: o1
// Bitmap row converters of the first image family (the buffer is at +0x1C,
// like cGZImageConv2): inferred names.
#include <string.h>
#include "gzcom.h"

struct tFmt_0097739E
{
	uint32_t a, b;
};

class tBuf_0097739E : public cIGZUnknown
{
public:
	virtual bool SetSize(uint32_t w, uint32_t h, tFmt_0097739E f) = 0;   // +0x0C
	virtual void Reset() = 0;                                  // +0x10
	virtual void s5_0097739E() = 0;
	virtual bool Lock(uint32_t flags) = 0;                     // +0x18
	virtual bool Unlock(uint32_t flags) = 0;                   // +0x1C
	virtual void s8_0097739E() = 0;
	virtual uint32_t GetWidth() = 0;                           // +0x24
	virtual uint32_t GetHeight() = 0;                          // +0x28
	virtual void s11_0097739E() = 0; virtual void s12_0097739E() = 0; virtual void s13_0097739E() = 0; virtual void s14_0097739E() = 0;
	virtual tFmt_0097739E GetFormat_0097739E() = 0;                              // +0x3C
	virtual int32_t GetBitsPerPixel_0097739E() = 0;                     // +0x40
	virtual uint32_t GetBytesPerPixel_0097739E() = 0;                   // +0x44
	virtual void s18_0097739E() = 0; virtual void s19_0097739E() = 0; virtual void s20_0097739E() = 0; virtual void s21_0097739E() = 0;
	virtual void PutPixel_0097739E(uint32_t x, uint32_t y, uint32_t c) = 0;   // +0x58
	virtual void s23_0097739E() = 0; virtual void s24_0097739E() = 0; virtual void s25_0097739E() = 0; virtual void s26_0097739E() = 0;
	virtual void s27_0097739E() = 0; virtual void s28_0097739E() = 0; virtual void s29_0097739E() = 0;
	virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0;   // +0x78
	virtual void ColorToRGB_0097739E(uint32_t c, uint8_t *r, uint8_t *g, uint8_t *b) = 0;   // +0x7C
	virtual void s32_0097739E() = 0; virtual void s33_0097739E() = 0;
	virtual uint8_t *Bits() = 0;                               // +0x88
	virtual uint32_t Pitch() = 0;                               // +0x8C
};

struct tDib_0097739E
{
	uint32_t size;
	int32_t width;
	int32_t height;
	uint8_t pad[0x28 - 12];
	uint8_t pal[256][4];
};

bool __stdcall f135Rows24to16_0097739E(tBuf_0097739E *b, const uint8_t *src, int w, int h);

struct cF135Conv_0097739E
{
	char pad[0x1C];
	tBuf_0097739E *buf;
	bool Conv24b_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv24c_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv24d_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv24e_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv8a_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv8b_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv8c_0097739E(const tDib_0097739E *dib, const uint8_t *src);
	bool Conv4(const tDib_0097739E *dib, const uint8_t *src);
};




#pragma code_seg(".text$0097739E")
bool cF135Conv_0097739E::Conv4(const tDib_0097739E *dib, const uint8_t *src)
{
	uint32_t palette[16];
	for (int i = 0; i < 16; i++)
		palette[i] = buf->MakeColor(dib->pal[i][2], dib->pal[i][1], dib->pal[i][0]);
	int w = dib->width;
	int h = dib->height;
	uint32_t stride = buf->Pitch() >> 1;
	uint16_t *bits = (uint16_t *)buf->Bits();
	int rowBytes = (w + (w & 1)) / 2;
	int pad = ((rowBytes - 1) | 3) - rowBytes + 1;
	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			int pair = *src++;
			*(bits + (h - 1 - y) * stride + x) = (uint16_t)palette[(pair >> 4) & 0xf];
			x++;
			*(bits + (h - 1 - y) * stride + x) = (uint16_t)palette[pair & 0xf];
		}
		src += pad;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
