struct G191_00741AB0 {
	char unknown_0x00[0x28];
	unsigned w, h;
	char pad_0x30[0x38-0x30];
	unsigned stride, h2;
	char pad_0x40[0x6c-0x40];
	unsigned char *cells;
	char pad_0x70[0x7c-0x70];
	float thr;
	bool IsEvenTriangleHidden(unsigned x, unsigned y);
	bool IsOddTriangleHidden(unsigned x, unsigned y);
	bool IsSeaVertex(unsigned x, unsigned y);
};
#pragma code_seg(".text$00741AB0")
bool G191_00741AB0::IsEvenTriangleHidden(unsigned x, unsigned y)
{
	if (x >= w) return false; if (y >= h) return false;
	return (cells[(stride * y + x) * 0x24 + 0x22] >> 5) & 1;
}
#pragma code_seg()
#pragma code_seg(".text$00741AF0")
bool G191_00741AB0::IsOddTriangleHidden(unsigned x, unsigned y)
{
	if (x >= w) return false; if (y >= h) return false;
	return (cells[(stride * y + x) * 0x24 + 0x22] >> 6) & 1;
}
#pragma code_seg()
#pragma code_seg(".text$00741B30")
bool G191_00741AB0::IsSeaVertex(unsigned x, unsigned y)
{
	if (x >= stride) return false; if (y >= h2) return false;
	return *(float*)(cells + (stride * y + x) * 0x24) < thr;
}
#pragma code_seg()
