// no flags
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct ColorBlock_008D1030
{
	uint16_t color0;
	uint16_t color1;
	uint32_t indices;
};

void __stdcall WriteBlock4x4_008D1030(uint32_t *dst, int pitch, uint32_t indices, const uint32_t *colors);   // 0x008D0FD0

inline uint32_t To8888_008D1030(uint16_t color)
{
	uint32_t rb = ((color & 0xf800) << 5) + (color & 0x1f);
	uint32_t g = color & 0x7e0;
	rb <<= 3;
	return ((((g << 5) + (g >> 1)) & 0xff00) + (((rb >> 5) + rb) & 0xff00ff)) | 0xff000000;
}

inline uint32_t Mix_008D1030(uint32_t a, uint32_t b)
{
	uint32_t greenB = (b >> 8) & 0xff00ff;
	uint32_t greenA = (a >> 8) & 0xff00ff;
	uint32_t redBlueB = b & 0xff00ff;
	uint32_t redBlueA = a & 0xff00ff;
	return (((redBlueA * 171 + redBlueB * 85 + 0x800080) >> 8) & 0xff00ff) + ((greenA * 171 + greenB * 85 + 0x800080) & 0xff00ff00);
}

inline uint32_t Average_008D1030(uint32_t a, uint32_t b)
{
	return (a | b) - (((a ^ b) >> 1) & 0x7f7f7f7f);
}

#pragma code_seg(".text$008D1030")
void __cdecl DecodeDXT1to8888_008D1030(uint32_t *dstPixels, int dpitch, const ColorBlock_008D1030 *srcBlocks, int spitch, int w, int h)
{
	if (!w || !h)
		return;
	const ColorBlock_008D1030 *src = srcBlocks;
	uint32_t *dst = dstPixels;
	int srcSkip = spitch - w;
	int dstSkip = (dpitch - w * 4) * 4;
	do
	{
		int n = w;
		do
		{
			uint32_t pal[4];
			pal[0] = To8888_008D1030(src->color0);
			pal[1] = To8888_008D1030(src->color1);
			if (src->color0 > src->color1)
			{
				pal[2] = Mix_008D1030(pal[0], pal[1]);
				pal[3] = Mix_008D1030(pal[1], pal[0]);
			}
			else
			{
				pal[2] = Average_008D1030(pal[0], pal[1]);
				pal[3] = 0;
			}
			WriteBlock4x4_008D1030(dst, dpitch, src->indices, pal);
			dst += 4;
			++src;
		} while (--n);
		src += srcSkip;
		dst = (uint32_t *)((char *)dst + dstSkip);
	} while (--h);
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
