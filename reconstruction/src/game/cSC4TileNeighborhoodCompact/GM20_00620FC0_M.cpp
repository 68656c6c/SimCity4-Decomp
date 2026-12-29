struct G20Tile { unsigned v; void Set(int idx, unsigned char c); };
#pragma code_seg(".text$00620FC0")
void G20Tile::Set(int idx, unsigned char c)
{
	int s = idx * 8;
	v = (v & ~(0xff << s)) | (c << s);
}
#pragma code_seg()
