#ifndef SC4_SSLOTMAP_H
#define SC4_SSLOTMAP_H

typedef int i32;
typedef unsigned int u32;
typedef unsigned char u8;

struct sSlotMap
{
	u8 *buffer;
	u32 pad4;
	i32 freeCount;
	i32 total;
	u32 words[8];
	void FreeRange(i32 start, i32 length);   // 0x008DE470
};

#endif
