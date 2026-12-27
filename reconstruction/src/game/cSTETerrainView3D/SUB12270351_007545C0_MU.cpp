// cSTETerrainView3D_007545C0::DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum: draws the visible cells of a cell rectangle,
// first through the terrain's own vertex buffer, then the quads of the rows' second mesh through the driver's extension.
#include <algorithm>
#include <string.h>
#pragma intrinsic(memcpy)

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class cISGLVertexBufferExtension_007545C0
{
public:
	virtual bool QueryInterface(uint32_t id, void **result);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetBufferForFormat(uint32_t vertexFormat);                                          // +0x0c
	virtual void vfn_0x10_007545C0();
	virtual void vfn_0x14_007545C0();
	virtual void *Lock(uint32_t buffer, uint32_t vertexCount);                                           // +0x18
	virtual void *LockMore(uint32_t buffer, uint32_t vertexCount);                                       // +0x1c
	virtual void Unlock(uint32_t buffer);                                                                // +0x20
	virtual void vfn_0x24_007545C0();
	virtual void Draw(uint32_t buffer, uint32_t primitive, uint32_t indexCount, const uint16_t *indices);   // +0x28
};
class cISGLDriver_007545C0
{
public:
	virtual bool QueryInterface(uint32_t id, void **result);
};
struct SC4DrawContext_007545C0
{
	char pad_0x00[0x30];
	cISGLDriver_007545C0 *driver;             // +0x30
};

struct cSurfaceVertex_007545C0                // 0x20 bytes
{
	char pad_0x00[0x20];
};
struct cQuad_007545C0
{
	cSurfaceVertex_007545C0 vertices[4];
};
struct cTerrainRow_007545C0
{
	cQuad_007545C0 *quads;
	int pad_0x04[2];
};

class cSTEVertBufExtn_007545C0
{
public:
	bool Lock();                                                     // 0x0075C9F0
	void SetIndices(unsigned short *indices, bool oneBlockPerRow);   // 0x0075CAB0
	void Flush();                                                    // 0x0075CAD0
	void DrawSpan(int row, int first, int last);                     // 0x0075CB50
};

struct cRZRect
{
	int left, top, right, bottom;
};

extern uint16_t *gRowIndices_007545C0;        // 0x00B4C6F4
extern cSurfaceVertex_007545C0 *gSurfaceVertices_007545C0;   // 0x00B4C758
extern cSurfaceVertex_007545C0 *DAT_00b4c8b4_007545C0; // source vertices of the vertex buffer
extern uint8_t *gRowIsVisible_007545C0;       // 0x00B4C6D0
extern uint32_t *gVisibleRowStart_007545C0;   // 0x00B4C6D8
extern uint32_t *gVisibleRowEnd_007545C0;     // 0x00B4C6D4
extern uint16_t *gQuadOfCell_007545C0;        // 0x00B4C6B8
extern cTerrainRow_007545C0 *gRows_007545C0;           // 0x00B4C6B0
extern const uint16_t *gQuadIndices_007545C0; // 0x00B4C6B4
extern uint32_t gRowIndexCount_007545C0;      // 0x00B4C700
extern uint32_t gCellCountX_007545C0;         // 0x00B4C744
extern uint32_t gVertexCountX_007545C0;       // 0x00B4C74C
extern uint32_t gVertexCountZ_007545C0;       // 0x00B4C750

class cSTETerrainView3D_007545C0
{
public:
	void DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum(SC4DrawContext_007545C0 *context, cSTEVertBufExtn_007545C0 *vertexBuffer, cRZRect cells);

private:
	static int GetRowCount_007545C0() { return gVertexCountZ_007545C0; }
	static int GetColumnCount_007545C0() { return gVertexCountX_007545C0; }
	static int GetFirstColumn_007545C0(int row) { return gVisibleRowStart_007545C0[row]; }
	static int GetEndColumn_007545C0(int row) { return gVisibleRowEnd_007545C0[row]; }
	static bool IsRowVisible_007545C0(int row) { return gRowIsVisible_007545C0[row] || gRowIsVisible_007545C0[row + 1]; }
	char pad_0x00[0x98];
	uint32_t mFirstVisibleRow;       // +0x98
	uint32_t mLastVisibleRow;        // +0x9c
};

#pragma code_seg(".text$007545C0")
void cSTETerrainView3D_007545C0::DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum(SC4DrawContext_007545C0 *context, cSTEVertBufExtn_007545C0 *vertexBuffer, cRZRect cells)
{
	if (!vertexBuffer->Lock())
		return;
	DAT_00b4c8b4_007545C0 = gSurfaceVertices_007545C0;
	vertexBuffer->SetIndices(gRowIndices_007545C0, true);
	int firstRow = std::max(0, cells.top);
	int endRow = std::min<int>(GetRowCount_007545C0(), cells.bottom);
	cells.left = std::max(0, cells.left);
	cells.right = std::min<int>(GetColumnCount_007545C0(), cells.right);
	firstRow = std::max<int>(firstRow, mFirstVisibleRow);
	endRow = std::min<int>(endRow, mLastVisibleRow);
	int row;
	for (row = firstRow; row < endRow - 1; ++row)
	{
		if (IsRowVisible_007545C0(row))
		{
			int first = cells.left;
			int last = cells.right;
			first = std::max<int>(first, GetFirstColumn_007545C0(row));
			last = std::min<int>(last, GetEndColumn_007545C0(row));
			int endCell = last - 1;
			int triangleCount = (endCell - first) * 2;
			if (triangleCount > 0)
				vertexBuffer->DrawSpan(row, first, endCell);
		}
	}
	vertexBuffer->Flush();
	cISGLVertexBufferExtension_007545C0 *extension;
	context->driver->QueryInterface(0x9cd86f9, reinterpret_cast<void **>(&extension));
	uint32_t buffer = extension->GetBufferForFormat(11);
	void *vertices = 0;
	int triangleTotal = 0;
	for (row = firstRow; row < endRow - 1; ++row)
	{
		if (IsRowVisible_007545C0(row))
		{
			int first = cells.left;
			int last = cells.right;
			first = std::max<int>(first, GetFirstColumn_007545C0(row));
			last = std::min<int>(last, GetEndColumn_007545C0(row));
			if (last > first)
			{
				int rowBase = (gCellCountX_007545C0 + 1) * row;
				int firstQuad = gQuadOfCell_007545C0[rowBase + first];
				int lastQuad = gQuadOfCell_007545C0[rowBase + last - 1];
				if (firstQuad < lastQuad)
				{
					int vertexCount = (lastQuad - firstQuad) * 4;
					if (vertices)
					{
						vertices = (triangleTotal + vertexCount / 2) * 3 <= gRowIndexCount_007545C0 ? extension->LockMore(buffer, vertexCount) : 0;
						if (!vertices)
						{
							extension->Unlock(buffer);
							extension->Draw(buffer, 0, triangleTotal * 3, gQuadIndices_007545C0);
						}
						else
							triangleTotal += vertexCount / 2;
					}
					if (!vertices)
					{
						vertices = extension->Lock(buffer, vertexCount);
						triangleTotal = vertexCount / 2;
					}
					if (vertices)
						memcpy(vertices, &gRows_007545C0[row].quads[firstQuad], vertexCount * sizeof(cSurfaceVertex_007545C0));
				}
			}
		}
	}
	if (vertices)
	{
		extension->Unlock(buffer);
		extension->Draw(buffer, 0, triangleTotal * 3, gQuadIndices_007545C0);
	}
	extension->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
