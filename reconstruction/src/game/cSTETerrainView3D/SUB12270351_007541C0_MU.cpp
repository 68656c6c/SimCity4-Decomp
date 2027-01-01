#include <algorithm>
#include "cRZRect.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"

struct cSurfaceVertex_007541C0                // 0x20 bytes
{
	char pad_0x00[0x20];
};
struct cQuad_007541C0
{
	cSurfaceVertex_007541C0 vertices[4];
};
struct cTerrainRow_007541C0
{
	cQuad_007541C0 *quads;
	int pad_0x04[2];
};
extern uint16_t *gRowIndices_007541C0;        // 0x00B4C6F4
extern cSurfaceVertex_007541C0 *gSurfaceVertices_007541C0;   // 0x00B4C758
extern bool *gRowIsVisible_007541C0;          // 0x00B4C6D0
extern int *gVisibleRowStart_007541C0;        // 0x00B4C6D8
extern int *gVisibleRowEnd_007541C0;          // 0x00B4C6D4
extern uint16_t *gQuadOfCell_007541C0;        // 0x00B4C6B8
extern cTerrainRow_007541C0 *gRows_007541C0;           // 0x00B4C6B0
extern int gRowIndexCount_007541C0;           // 0x00B4C700
extern int gVertexCountX_007541C0;            // 0x00B4C74C
extern int gVertexCountZ_007541C0;            // 0x00B4C750

inline int GetRowCount_007541C0() { return gVertexCountZ_007541C0; }
inline int GetColumnCount_007541C0() { return gVertexCountX_007541C0; }
inline int GetFirstColumn_007541C0(int row) { return gVisibleRowStart_007541C0[row]; }
inline int GetEndColumn_007541C0(int row) { return gVisibleRowEnd_007541C0[row]; }
inline bool IsRowVisible_007541C0(int row) { return gRowIsVisible_007541C0[row] || gRowIsVisible_007541C0[row + 1]; }

#pragma code_seg(".text$007541C0")
void cSTETerrainView3D::DrawTerrainMeshSubsetInDrawFrustum(cRZRect cells, SC4DrawContext *context)
{
	int firstRow = std::max(0, cells.top);
	int endRow = std::min<int>(GetRowCount_007541C0(), cells.bottom);
	cells.left = std::max(0, cells.left);
	cells.right = std::min<int>(GetColumnCount_007541C0(), cells.right);
	int firstTerrainRow = firstTerrainDrawRow;
	firstRow = std::max(firstRow, firstTerrainRow);
	int endTerrainRow = endTerrainDrawRow;
	endRow = std::min(endRow, endTerrainRow);
	for (int row = firstRow; row < endRow - 1; ++row)
	{
		if (IsRowVisible_007541C0(row))
		{
			int first = cells.left;
			int last = cells.right;
			first = std::max<int>(first, GetFirstColumn_007541C0(row));
			last = std::min<int>(last, GetEndColumn_007541C0(row));
			if (first < last)
			{
				context->SetVertexBuffer(11, gVertexCountX_007541C0 * 2, &gSurfaceVertices_007541C0[gVertexCountX_007541C0 * row]);
				context->SetIndexBuffer(gRowIndexCount_007541C0, &gRowIndices_007541C0[gRowIndexCount_007541C0 * row]);
				int triangleCount = (last - first) * 2 - 2;
				if (triangleCount > 0)
					context->DrawPrimsIndexed(0, first * 6, triangleCount * 3);
				int rowStart = gVertexCountX_007541C0 * row;
				int firstQuad = gQuadOfCell_007541C0[rowStart + first];
				int lastQuad = gQuadOfCell_007541C0[rowStart + last - 1];
				if (firstQuad < lastQuad)
					context->DrawPrims(6, 11, (lastQuad - firstQuad) * 4, gRows_007541C0[row].quads[firstQuad].vertices);
			}
		}
	}
}
#pragma code_seg()
