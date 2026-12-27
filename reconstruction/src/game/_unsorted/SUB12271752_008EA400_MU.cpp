// Software rasterizer: 16-bit 4444 pixels expanded to 32 bits, for the tables that BuildExpandTables
// (0x008EA4E0) fills (names inferred). In the original these are statics of that function's file and
// also take two empty format tags on the stack; __fastcall gives the same register for the pixel.
typedef unsigned int uint32_t;

// One colour component of a pixel, count bits wide at bit from, widened to 8 bits at bit to.
// A single bit becomes 0 or 0xff; the top bits of a wider one are repeated below it.
inline uint32_t ConvertComponent_008EA400(uint32_t pixel, int from, int count, int to)
{
	if (count == 1)
		return -(int)((pixel >> from) & 1) & (0xffu << to);
	uint32_t value = ((pixel >> from) & ((1 << count) - 1)) << (to + 8 - count);
	if (count < 8)
		value += value >> count;
	return value & (0xffu << to);
}

#pragma code_seg(".text$008EA400")
uint32_t __fastcall ConvertBGRA4444ToARGB8888_008EA400(uint32_t pixel)
{
	return ConvertComponent_008EA400(pixel, 0, 4, 24) + ConvertComponent_008EA400(pixel, 4, 4, 16)
		+ ConvertComponent_008EA400(pixel, 8, 4, 8) + ConvertComponent_008EA400(pixel, 12, 4, 0);
}

#pragma code_seg(".text$008EA470")
uint32_t __fastcall ConvertARGB4444ToARGB8888_008EA400(uint32_t pixel)
{
	return ConvertComponent_008EA400(pixel, 12, 4, 24) + ConvertComponent_008EA400(pixel, 8, 4, 16)
		+ ConvertComponent_008EA400(pixel, 4, 4, 8) + ConvertComponent_008EA400(pixel, 0, 4, 0);
}
#pragma code_seg()
