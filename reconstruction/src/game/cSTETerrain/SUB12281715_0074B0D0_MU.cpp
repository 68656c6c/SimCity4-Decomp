// Terrain: collects the cells and the vertices around each vertex that a reconciliation has moved.
#include <math.h>
#include "sc4_asm.h"
#include "cSTETerrain.h"
#include "SC4Rect.h"

class cResponseCurve_0074B0D0
{
public:
	float GetOutputValue(float input);   // 0x005F4250
};
extern cResponseCurve_0074B0D0 gReconcileCurve_0074B0D0;   // 0x00B4BD64

#pragma code_seg(".text$0074B0D0")
void cSTETerrain::ComputeCellsAndVertsAffectedByReconcilliation(const std::map<int32_t, float> &heights, std::hash_set<int32_t> &affectedCells, std::hash_set<int32_t> &affectedVertices)
{
	std::map<int32_t, float>::const_iterator end = heights.end();
	for (std::map<int32_t, float>::const_iterator it = heights.begin(); it != end; ++it)
	{
		uint32_t index = it->first;
		uint32_t x = index % vertexCountX;
		uint32_t z = index / vertexCountX;
		int radius = RoundToInt(gReconcileCurve_0074B0D0.GetOutputValue(fabsf(it->second - vertices[index].height)));

		SC4Rect<int32_t> vertexRect;
		vertexRect.left = x - radius;
		if (vertexRect.left < 0)
			vertexRect.left = 0;
		vertexRect.right = x + radius;
		if (vertexRect.right > cellCountX)
			vertexRect.right = cellCountX;
		vertexRect.top = z - radius;
		if (vertexRect.top < 0)
			vertexRect.top = 0;
		vertexRect.bottom = z + radius;
		if (vertexRect.bottom > cellCountZ)
			vertexRect.bottom = cellCountZ;

		SC4Rect<int32_t> cellRect = vertexRect;
		if (cellRect.left > 0)
			cellRect.left--;
		if (cellRect.right > maxCellX)
			cellRect.right = maxCellX;
		if (cellRect.top > 0)
			cellRect.top--;
		if (cellRect.bottom > maxCellZ)
			cellRect.bottom = maxCellZ;

		for (int row = vertexRect.top; row <= vertexRect.bottom; row++)
		{
			int first = vertexCountX * row;
			for (int i = first + vertexRect.left; i <= first + vertexRect.right; i++)
				affectedVertices.insert(i);
		}
		for (int row = cellRect.top; row <= cellRect.bottom; row++)
		{
			int first = cellCountX * row;
			for (int i = first + cellRect.left; i <= first + cellRect.right; i++)
				affectedCells.insert(i);
		}
	}
}
#pragma code_seg()
