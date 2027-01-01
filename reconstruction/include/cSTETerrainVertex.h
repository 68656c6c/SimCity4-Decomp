#ifndef SC4_CSTETERRAINVERTEX_H
#define SC4_CSTETERRAINVERTEX_H

// A vertex of cSTETerrain (0x24 bytes). Init() (0x0074FEA0) allocates and clears them. The names are ours.
#include "cS3DVector3.h"
#include "cTextureWeights.h"

struct cSTETerrainVertex
{
	float height;
	cS3DVector3 normal;                              // +0x04, 0x007417D0
	char pad_0x10[6];
	cTextureWeights textures;                        // +0x16, 0x0075B460
	// 8: touches a cliff (0x00742FC0), 0x10: shore (0x007428E0), 0x20 and 0x40: even and odd triangle hidden (0x007418F0), 0x400: volcanic ash
	// (0x00748950), 0x800: triangulation flipped (0x00742FC0), 0x4000: height locked (0x00744AF0),
	// 1 and 2: marks of CreateFlatAreas() (0x0074A220)
	unsigned short flags;                            // +0x22
};

#endif
