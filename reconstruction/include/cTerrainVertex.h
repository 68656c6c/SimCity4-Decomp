#ifndef SC4_CTERRAINVERTEX_H
#define SC4_CTERRAINVERTEX_H

#include "cTextureWeights.h"

struct cTerrainVertex                                   // 0x24 bytes
{
	char pad_0x00[0x16];
	cTextureWeights textures;                           // +0x16
	char pad_0x22[2];
};

#endif
