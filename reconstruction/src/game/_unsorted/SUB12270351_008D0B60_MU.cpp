// Software copy with a tint for the Direct3D 7 driver (names inferred): every pixel is multiplied by the colour, channel by channel.
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

// Parameters: the binary never reuses the slots of the two surfaces, of height and of color, but it does reuse the one of
// width (in 008D09C0). By-value structs give exactly that in all four tint functions; how the fields are grouped is inferred.
struct TintTarget_008D0B60
{
	uint16_t *bits;
	int pitch;         // bytes; turned into the row skip
};
struct TintSource_008D0B60
{
	const uint16_t *bits;
	int pitch;
};
struct TintHeightColor_008D0B60
{
	int height;
	uint32_t color;    // 8888
};

#pragma code_seg(".text$008D0B60")
void __cdecl Tint1555_008D0B60(TintTarget_008D0B60 target, TintSource_008D0B60 source, int width, TintHeightColor_008D0B60 last)
{
	const uint16_t *src = source.bits;
	uint16_t *dst = target.bits;
	target.pitch -= width * 4;
	source.pitch -= width * 4;
	uint32_t alpha = (last.color >> 16) & 0x8000;
	uint32_t red = (last.color >> 19) & 0x1f;
	uint32_t green = (last.color >> 11) & 0x1f;
	uint32_t blue = (last.color >> 3) & 0x1f;
	do
	{
		int n = width;
		do
		{
			uint32_t pixel = *src;
			uint32_t redBlue = (pixel & 0x7c00) * red + (pixel & 0x1f) * blue + 0x4010;
			uint32_t greenSum = (pixel & 0x3e0) * green + 0x200;
			*dst = (uint16_t)((((redBlue & 0xf83e0) + (greenSum & 0x7c00)) >> 5) + (alpha & pixel));
			++src;
			++dst;
		} while (--n);
		dst = (uint16_t *)((char *)dst + target.pitch);
		src = (const uint16_t *)((const char *)src + source.pitch);
	} while (--last.height);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
