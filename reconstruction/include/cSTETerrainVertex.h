#ifndef SC4_CSTETERRAINVERTEX_H
#define SC4_CSTETERRAINVERTEX_H

struct cSTETerrainVertex
{
	float height;
	char pad_0x04[0x1e];
	unsigned short flags;                            // +0x22
};

#endif
