// nSGLDX7::cGDriver::DrawArrays, the Direct3D 7 driver (names of members and
// helpers are inferred). Quads, strips and fans are drawn as
// indexed triangle lists; the other primitive types go to Direct3D directly.
#include "DX7Driver.h"

namespace nSGLDX7
{
extern const uint32_t kPrimType[];   // 0x00AC44CC, D3DPRIMITIVETYPE by eGDPrimType

// index builders: triangle lists over consecutive vertices
void BuildQuadListIndices(int vertexCount, uint16_t *out);              // 0x0088B460
void QuadStripToTriangles(int vertexCount, uint16_t *out);              // 0x0088B4C0
void TriangleStripToTriangles_0088B510(int indexCount, uint16_t *out);  // 0x0088B510
void BuildTriangleFanIndices_0088B570(int indexCount, uint16_t *out);   // 0x0088B570

#pragma code_seg(".text$008857E0")
void cGDriver::DrawArrays(uint32_t gdPrimType, int32_t first, int32_t count)
{
	if (!devState->HasDirect3D())
		return;

	if (stagesDirty)
	{
		devState->Prepare();
		for (uint32_t i = 0; i < stageCount; i++)
		{
			if (stages[i].dirty)
			{
				IDirect3DDevice7 *d3dDevice = dev;
				cTexMgr *textures = texMgr;
				sStage *stage = &stages[i];
				stage->dirty = false;
				if (stage->Update(i, d3dDevice, textures) && stage->combineChanged != stage->texEnvParam)
				{
					stage->combineChanged = stage->texEnvParam;
					stage->Apply(i, d3dDevice);
				}
			}
		}
		stagesDirty = false;
	}

	if (count <= 0)
		return;

	const char *vertices = static_cast<const char *>(vertexPointer) + vertexStride * first;
	uint32_t d3dPrimType;
	uint16_t indexCount;
	uint16_t *indices;
	long hr;   // not set for an unknown primitive type (as in the original)
	switch (gdPrimType)
	{
	case 0: case 3: case 4: case 5:
		d3dPrimType = kPrimType[gdPrimType];
		hr = devState->QueueVersionA(vertexFormat, d3dPrimType, vertexStride, 0, count, vertices, 0, 0);
		break;
	case 6:   // quads
		indexCount = (uint16_t)(count / 2 * 3);
		indices = devState->IndexSpace(indexCount);
		BuildQuadListIndices(count, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 7:   // quad strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		QuadStripToTriangles(count, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 1:   // triangle strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		TriangleStripToTriangles_0088B510(indexCount, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 2:   // triangle fan
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		BuildTriangleFanIndices_0088B570(indexCount, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	}
	if (hr)
		lastError = MapHR(hr);
}
}  // namespace nSGLDX7
#pragma code_seg()
