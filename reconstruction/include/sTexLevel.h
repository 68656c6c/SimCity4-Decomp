#ifndef SC4_STEXLEVEL_H
#define SC4_STEXLEVEL_H

typedef unsigned int u32;
typedef unsigned char u8;

struct sTexLevel
{
	u32 a, b, c;
	u8 *d;     // +0x0c the level's own copy of the pixels (block formats)
	u8 f10, f11;   // +0x10 the copy is DXT5 / +0x11 the copy must be uploaded
	u8 pad[2];
	sTexLevel() { a = 0; d = 0; }
	bool Realloc(u32 size, u8 dxt5);   // 0x008DE530
};

#endif
