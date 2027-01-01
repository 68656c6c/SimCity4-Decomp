#include "SC4DrawContext.h"
#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"

struct cSurfaceVertex_0075B460                                   // 0x20 bytes
{
	char pad_0x00[0xf];
	unsigned char alpha;                                // +0x0f
	char pad_0x10[0x10];
};
extern int gTextureDetail_0075B460;                              // 0xB4C70C
extern int ***gTexturesByDetail_0075B460[];                    // 0xB4C670
extern int gVertexCountX_0075B460;                               // 0xB4C74C
extern cSurfaceVertex_0075B460 *gSurfaceVertices_0075B460;                // 0xB4C758
extern int gRowIndexCount_0075B460;                              // 0xB4C700
extern unsigned short *gRowIndices_0075B460;                     // 0xB4C6F4
extern int *gVisibleRowStart_0075B460;                           // 0xB4C6D8
extern int *gVisibleRowEnd_0075B460;                             // 0xB4C6D4
extern std::list<cSTETerrainView3D::tTextureSpans> *gTextureSpansOfRow_0075B460;    // 0xB4C7E0

// Bodies of 0x75B010 and 0x75B1D0 (same behaviour as the integrated ones, not byte-exact here). The caller must see them: it keeps rowSpans.begin() in a register across the calls
// although the vector is passed by reference.
inline bool cSTETerrainView3D::AddVisibleSpans(int32_t row, const tTextureSpans &source, std::vector<tRenderTexInfo> &rowSpans)
{
	tRenderTexInfo *target = 0;
	for (std::list<tCellSpan>::const_iterator span = source.spans.begin(), end = source.spans.end(); span != end; ++span)
	{
		int first = span->first;
		if (first <= gVisibleRowStart_0075B460[row])
			first = gVisibleRowStart_0075B460[row];
		int last = span->last;
		if (last >= gVisibleRowEnd_0075B460[row] - 1)
			last = gVisibleRowEnd_0075B460[row] - 1;
		if (first <= last)
		{
			tCellSpan visible;
			visible.first = first;
			visible.last = last;
			if (!target)
			{
				rowSpans.push_back(tRenderTexInfo());
				target = &rowSpans.back();
				target->row = row;
			}
			target->spans.push_back(visible);
		}
	}
	return target != 0;
}
inline void cSTETerrainView3D::GetNextTextureToDraw(std::vector<int32_t> &rows, int32_t &index, std::set<unsigned long> &drawnTextures, unsigned long &texture, std::vector<tRenderTexInfo> &rowSpans)
{
	typedef std::list<tTextureSpans>::const_iterator tIterator_0075B460;
	rowSpans.clear();
	int count = rows.size();
	for (; index < count; ++index)
	{
		int row = rows[index];
		for (tIterator_0075B460 it = gTextureSpansOfRow_0075B460[row].begin(), end = gTextureSpansOfRow_0075B460[row].end(); it != end; ++it)
		{
			if (drawnTextures.find(it->texture) == drawnTextures.end() && AddVisibleSpans(row, *it, rowSpans))
			{
				texture = it->texture;
				for (int i = index + 1; i < count; ++i)
				{
					int otherRow = rows[i];
					for (tIterator_0075B460 other = gTextureSpansOfRow_0075B460[otherRow].begin(), otherEnd = gTextureSpansOfRow_0075B460[otherRow].end(); other != otherEnd; ++other)
					{
						if (other->texture == texture)
						{
							AddVisibleSpans(otherRow, *other, rowSpans);
							break;
						}
						if (other->texture > texture)
							break;
					}
				}
				return;
			}
		}
	}
}
inline int GetTexture_0075B460(unsigned long texture) { return (*gTexturesByDetail_0075B460[gTextureDetail_0075B460][texture & 0xffff0fff])[(texture >> 12) & 0xf]; }

#pragma code_seg(".text$0075B460")
void cSTETerrainView3D::DrawTerrainSurfaceRows(SC4DrawContext *context, std::vector<int32_t> &rows)
{
	std::set<unsigned long> drawnTextures;
	const cSTETerrainVertex *vertices = terrain->vertices;
	unsigned long texture;
	std::vector<tRenderTexInfo> rowSpans;
	int index = 0;
	for (GetNextTextureToDraw(rows, index, drawnTextures, texture, rowSpans); !rowSpans.empty(); GetNextTextureToDraw(rows, index, drawnTextures, texture, rowSpans))
	{
		drawnTextures.insert(texture);
		context->SetTexture(GetTexture_0075B460(texture), 0);
		for (std::vector<tRenderTexInfo>::iterator it = rowSpans.begin(); it != rowSpans.end(); ++it)
		{
			int rowStart = it->row * gVertexCountX_0075B460;
			context->SetVertexBuffer(0xb, gVertexCountX_0075B460 * 2, gSurfaceVertices_0075B460 + rowStart);
			context->SetIndexBuffer(gRowIndexCount_0075B460, gRowIndices_0075B460 + it->row * gRowIndexCount_0075B460);
			for (std::list<tCellSpan>::iterator span = it->spans.begin(), end = it->spans.end(); span != end; ++span)
			{
				int first = span->first;
				int last = span->last;
				int upper = rowStart + first;
				int lower = gVertexCountX_0075B460 + upper;
				int lastVertex = last + rowStart;
				for (; upper <= lastVertex; ++upper, ++lower)
				{
					gSurfaceVertices_0075B460[upper].alpha = vertices[upper].textures.GetAlpha(texture);
					gSurfaceVertices_0075B460[lower].alpha = vertices[lower].textures.GetAlpha(texture);
				}
				int triangleCount = (last - first) * 2;
				if (triangleCount > 0)
					context->DrawPrimsIndexed(0, first * 6, triangleCount * 3);
			}
		}
	}
}
#pragma code_seg()
