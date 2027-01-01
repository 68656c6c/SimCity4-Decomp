#ifndef SC4_CSTESELECTEDTERRAINAREA_H
#define SC4_CSTESELECTEDTERRAINAREA_H

// cSTESelectedTerrainArea: marks the selected cells of the terrain (0xc8 bytes, 0x0075C420 allocates it). Class name and functions are names of the
// Mac build unless marked. Bases and virtual functions: constructor (0x00751BC0), class tables 0x00AB42F8 and 0x00AB430C. In the Mac build the two
// bases come through cSC4ViewObject3D. The fields and the functions for drawing are not declared here.
#include <vector>
#include "cISC4ViewObject3D.h"
#include "cRZUnknown.h"
#include "SC4Point.h"
#include "SC4Rect.h"

class cGZPersistResourceKey;
class cSTETerrain;

class cSTESelectedTerrainArea : public cISC4ViewObject3D, public cRZUnknown
{
public:
	cSTESelectedTerrainArea();   // 0x00751BC0
	virtual ~cSTESelectedTerrainArea();   // 0x00751C30
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005BCB40
	virtual uint32_t AddRef();   // 0x005BE3E0
	virtual uint32_t Release();   // 0x005BCB30

	// cISC4ViewObject3D
	virtual bool Update(SC4DrawContext *context);   // 0x007514F0
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);   // 0x00735290

	bool Init(cSTETerrain *terrain);   // 0x00750AA0
	bool Shutdown();   // 0x007505C0
	void ClearSelections();   // 0x00750CA0, our name: cSTETerrainView3D::ClearCurrentSelections() calls it

	// The Mac build has the name of the last one. The others are called from the functions of this name in cSTETerrainView3D. The signed color is a
	// number from 0 to 4 (0x00750FC0, 0x007519A0), the unsigned one is red, green, blue and alpha from the highest byte to the lowest (0x00751A70).
	// The orientation turns the texture by quarters (0x007504F0).
	bool MarkSelected(std::vector<SC4Point<int32_t> > &cells, int32_t color, bool clearPreviousSelections);   // 0x007516D0
	bool MarkSelected(SC4Rect<int32_t> &cells, int32_t color, bool clearPreviousSelections);   // 0x00751780
	bool MarkSelected(const SC4Point<int32_t> &cell, int32_t color, bool clearPreviousSelections);   // 0x00751910
	bool MarkSelected(const SC4Point<int32_t> &cell, const cGZPersistResourceKey &textureKey, uint8_t orientation, bool isFlipped,
		int32_t color, uint8_t alpha, bool clearPreviousSelections);   // 0x007519A0
	bool MarkSelected(const SC4Point<int32_t> &cell, const cGZPersistResourceKey &textureKey, uint8_t orientation, bool isFlipped,
		uint32_t color, int32_t combinerOperation, bool clearPreviousSelections);   // 0x00751A70
};

#endif
