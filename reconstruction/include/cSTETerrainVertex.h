#ifndef SC4_CSTETERRAINVERTEX_H
#define SC4_CSTETERRAINVERTEX_H

// A vertex of cSTETerrain (0x24 bytes). Init() (0x0074FEA0) allocates and clears them. The names are ours.
#include "cS3DVector3.h"
#include "cTextureWeights.h"

struct cSTETerrainVertex
{
	float height;
	cS3DVector3 normal;                              // +0x04, 0x007417D0
	unsigned char textureLight[3];                   // +0x10, red, green, blue: color of the textures at this vertex, 0x0075BD10
	unsigned char groundLight[3];                    // +0x13, the same for the surface below the textures
	cTextureWeights textures;                        // +0x16, 0x0075B460
	// 8: touches a cliff (0x00742FC0), 0x10: shore (0x007428E0), 0x20 and 0x40: even and odd triangle hidden (0x007418F0), 0x400: volcanic ash
	// (0x00748950), 0x800: triangulation flipped (0x00742FC0), 0x4000: height locked (0x00744AF0),
	// 1 and 2: marks of CreateFlatAreas() (0x0074A220)
	unsigned short flags;                            // +0x22
};

// A vertex as cSTETerrainView3D draws it (0x20 bytes): of the terrain (0x00B4C758) and the water (0x00B4C75C). The names are ours.
struct cSTESurfaceVertex
{
	float x, y, z;
	unsigned char blue, green, red, alpha;           // +0x0c, 0x0075BD10
	float u, v;                                      // +0x10, 0x00751C80
	char pad_0x18[8];
};

#endif
