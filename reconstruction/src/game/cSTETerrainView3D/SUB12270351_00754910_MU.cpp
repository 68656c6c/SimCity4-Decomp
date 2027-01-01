#include <algorithm>
#include <string.h>
#include "cRZRect.h"
#include "cIGZGDriver.h"
#include "SC4DrawContext.h"
#include "cSTETerrainView3D.h"
#pragma intrinsic(memcpy)

class cISGLVertexBufferExtension_00754910
{
public:
	virtual bool QueryInterface(uint32_t iid, void **result) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t GetBufferForFormat(uint32_t vertexFormat) = 0;
	virtual void vfn_0x10_00754910() = 0;
	virtual void vfn_0x14_00754910() = 0;
	virtual void *Lock(uint32_t buffer, uint32_t vertexCount) = 0;
	virtual void *LockMore(uint32_t buffer, uint32_t vertexCount) = 0;
	virtual void Unlock(uint32_t buffer) = 0;
	virtual void vfn_0x24_00754910() = 0;
	virtual void Draw(uint32_t buffer, uint32_t primitive, uint32_t indexCount, const void *indices) = 0;
};

struct tTerrainRow_00754910 { const char *vertices; int pad_0x04[2]; };

extern bool *gRowIsVisible_00754910;          // 0x00B4C6C0
extern int *gRowSpanStart_00754910;           // 0x00B4C6C8
extern int *gRowSpanEnd_00754910;             // 0x00B4C6C4
extern uint16_t *gCellVertexIndex_00754910;   // 0x00B4C6B8
extern tTerrainRow_00754910 *gRows_00754910;           // 0x00B4C6B0
extern const void *gQuadIndices_00754910;     // 0x00B4C6B4
extern uint16_t *gRowIndices_00754910;        // 0x00B4C6F4
extern uint32_t gMaxQuadIndices_00754910;     // 0x00B4C700
extern int gCellCountX_00754910;              // 0x00B4C744
extern int gMaxCellX_00754910;                // 0x00B4C74C
extern int gMaxCellZ_00754910;                // 0x00B4C750
extern uint32_t gTextureStageCount_00754910;  // 0x00B4C758
extern uint32_t gActiveStageCount_00754910;   // 0x00B4C8B4

inline int GetRowCount_00754910() { return gMaxCellZ_00754910; }
inline int GetColumnCount_00754910() { return gMaxCellX_00754910; }
inline int GetFirstColumn_00754910(int row) { return gRowSpanStart_00754910[row]; }
inline int GetEndColumn_00754910(int row) { return gRowSpanEnd_00754910[row]; }
inline bool IsRowVisible_00754910(int row) { return gRowIsVisible_00754910[row] || gRowIsVisible_00754910[row + 1]; }

#pragma code_seg(".text$00754910")
void cSTETerrainView3D::DrawTerrainMeshSubsetWithVertBufExtensionInViewFrustum(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer, cRZRect cells)
{
	if (!vertexBuffer->CreateBuffer())
		return;
	gActiveStageCount_00754910 = gTextureStageCount_00754910;
	vertexBuffer->SetIndexBuffer(gRowIndices_00754910, true);
	int firstRow = std::max(0, cells.top);
	int endRow = std::min<int>(GetRowCount_00754910(), cells.bottom);
	cells.left = std::max(0, cells.left);
	cells.right = std::min<int>(GetColumnCount_00754910(), cells.right);
	int firstTerrainRow = firstTerrainViewRow;
	firstRow = std::max(firstRow, firstTerrainRow);
	int endTerrainRow = endTerrainViewRow;
	endRow = std::min(endRow, endTerrainRow);
	int row;
	for (row = firstRow; row < endRow - 1; ++row)
	{
		if (IsRowVisible_00754910(row))
		{
			int first = cells.left;
			int last = cells.right;
			first = std::max<int>(first, GetFirstColumn_00754910(row));
			last = std::min<int>(last, GetEndColumn_00754910(row));
			int endCell = last - 1;
			int triangleCount = (endCell - first) * 2;
			if (triangleCount > 0)
				vertexBuffer->DrawPrimsIndexedUsingVertBuf(row, first, endCell);
		}
	}
	vertexBuffer->FlushBuffer();
	cISGLVertexBufferExtension_00754910 *buffers;
	context->driver->QueryInterface(0x9cd86f9, (void **)&buffers);
	uint32_t buffer = buffers->GetBufferForFormat(11);
	void *vertices = 0;
	int triangleTotal = 0;
	for (row = firstRow; row < endRow - 1; ++row)
	{
		if (IsRowVisible_00754910(row))
		{
			int first = cells.left;
			int last = cells.right;
			first = std::max<int>(first, GetFirstColumn_00754910(row));
			last = std::min<int>(last, GetEndColumn_00754910(row));
			if (last > first)
			{
				int rowBase = (gCellCountX_00754910 + 1) * row;
				int firstVertex = gCellVertexIndex_00754910[rowBase + first];
				int lastVertex = gCellVertexIndex_00754910[rowBase + last - 1];
				if (firstVertex < lastVertex)
				{
					int vertexCount = (lastVertex - firstVertex) * 4;
					if (vertices)
					{
						vertices = (triangleTotal + vertexCount / 2) * 3 <= gMaxQuadIndices_00754910 ? buffers->LockMore(buffer, vertexCount) : 0;
						if (!vertices)
						{
							buffers->Unlock(buffer);
							buffers->Draw(buffer, 0, triangleTotal * 3, gQuadIndices_00754910);
						}
						else
							triangleTotal += vertexCount / 2;
					}
					if (!vertices)
					{
						vertices = buffers->Lock(buffer, vertexCount);
						triangleTotal = vertexCount / 2;
					}
					if (vertices)
						memcpy(vertices, gRows_00754910[row].vertices + firstVertex * 128, vertexCount * 32);
				}
			}
		}
	}
	if (vertices)
	{
		buffers->Unlock(buffer);
		buffers->Draw(buffer, 0, triangleTotal * 3, gQuadIndices_00754910);
	}
	buffers->Release();
}
#pragma code_seg()
