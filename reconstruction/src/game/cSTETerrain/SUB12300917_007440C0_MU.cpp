#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

typedef std::vector<std::vector<uint8_t> > tProximityMap_007440C0;
class cSC4MapUtilities_007440C0
{
public:
	static uint8_t FloodFillDistance(tProximityMap_007440C0 &map, uint8_t start, uint8_t range); // 0x005E5180
};
extern const SC4Rect<int32_t> DAT_00b0d698_007440C0;                                          // the empty rectangle
extern uint8_t DAT_00b0d58c_007440C0;                                            // greatest distance from water that matters

inline bool IsWaterVertex_007440C0(uint32_t vertex, const cSTESurfaceWater &water) { return water.vertices[vertex].depth > 0.0f; }   // 0x00745950

// inline in the original, unlike SC4Rect::UnionRect()
inline void UnionRect_007440C0(SC4Rect<int32_t> &rect, const SC4Rect<int32_t> &other)
{
	rect.left = rect.left < other.left ? rect.left : other.left;
	rect.top = rect.top < other.top ? rect.top : other.top;
	rect.right = rect.right > other.right ? rect.right : other.right;
	rect.bottom = rect.bottom > other.bottom ? rect.bottom : other.bottom;
}

#pragma code_seg(".text$007440C0")
// Collects the changed areas. Once they cover 100 cells or more, marks every vertex of the terrain 0 (water) or `farthest`
// (land) and lets the distances grow from the water.
void cSTETerrain::ComputeWaterProximityValues(const SC4Rect<int32_t> &changedArea)
{
	UnionRect_007440C0(pendingArea, changedArea);
	if ((pendingArea.bottom - pendingArea.top) * (pendingArea.right - pendingArea.left) >= 100)
	{
		field_0xa8 = 0;
		pendingArea = DAT_00b0d698_007440C0;
		uint8_t farthest = DAT_00b0d58c_007440C0 + 2;
		uint8_t start = 0xff;
		waterVertexCount = 0;
		for (uint32_t z = 0; z < vertexCountZ; ++z)
		{
			uint32_t rowStart = z * vertexCountX; // multiplied once per row in the binary, although the bound is reloaded
			for (uint32_t x = 0; x < vertexCountX; ++x)
			{
				if (IsWaterVertex_007440C0(rowStart + x, *surfaceWater))
				{
					waterProximity[z][x] = 0;
					++waterVertexCount;
				}
				else
					waterProximity[z][x] = farthest;
			}
		}
		if (waterVertexCount > 0)
			start = 0;
		if (start < farthest)
			cSC4MapUtilities_007440C0::FloodFillDistance(waterProximity, start, farthest - start - 1);
	}
}
#pragma code_seg()
