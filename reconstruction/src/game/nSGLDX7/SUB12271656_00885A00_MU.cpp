// nSGLDX7::cGDriver::DrawElements, the Direct3D 7 driver (names of members and
// helpers are inferred). The source indices are converted
// to 16 bits; quads, strips and fans become triangle lists.
#include "DX7Driver.h"

namespace nSGLDX7
{
extern const uint32_t kPrimType[];   // 0x00AC44CC, D3DPRIMITIVETYPE by eGDPrimType

// index converters: 8/16/32-bit source indices to a 16-bit list, returning the range used
void Copy8To16_00885A00(int count, const uint8_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088BC60
void Copy16To16_00885A00(int count, const uint16_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088BC00
void Copy32To16_00885A00(int count, const uint32_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088BBA0
void Quads8_00885A00(int count, const uint8_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088B7B0
void Quads16_00885A00(int count, const uint16_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088B6C0
void Quads32_00885A00(int count, const uint32_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088B5C0
void QuadStrip8_00885A00(int count, const uint8_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088BAA0
void QuadStrip16_00885A00(int count, const uint16_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088B980
void QuadStrip32_00885A00(int count, const uint32_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x0088B8B0
void StripToList8_00885A00(int count, const uint8_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x00882690
void StripToList16_00885A00(int count, const uint16_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x008824F0
void StripToList32_00885A00(int count, const uint32_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x008825D0
void FanToList8_00885A00(int count, const uint8_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x00882890
void FanToList16_00885A00(int count, const uint16_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x00882760
void FanToList32_00885A00(int count, const uint32_t *in, uint16_t *out, uint32_t *minIndex, uint32_t *maxIndex);   // 0x00882800

#pragma code_seg(".text$00885A00")
void cGDriver::DrawElements(uint32_t gdPrimType, int32_t count, uint32_t gdType, const void *indices)
{
	uint32_t minIndex, maxIndex;   // not set for an index type other than 1, 3 and 5 (as in the original)
	if (!devState->HasDirect3D())
		return;

	if (stagesDirty)
	{
		devState->Prepare();
		for (uint32_t i = 0; i < stages.size(); i++)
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

	const void *vertices = vertexPointer;
	uint32_t d3dPrimType;
	uint16_t indexCount;
	uint16_t *indices16;
	long hr;
	switch (gdPrimType)
	{
	default:
		return;
	case 0: case 3: case 4: case 5:
		indices16 = devState->IndexSpace(count);
		switch (gdType)
		{
		case 1: Copy8To16_00885A00(count, static_cast<const uint8_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 3: Copy16To16_00885A00(count, static_cast<const uint16_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 5: Copy32To16_00885A00(count, static_cast<const uint32_t *>(indices), indices16, &minIndex, &maxIndex); break;
		}
		d3dPrimType = kPrimType[gdPrimType];
		hr = devState->QueueVersionA(vertexFormat, d3dPrimType, vertexStride, minIndex, maxIndex - minIndex + 1, vertices, count, indices16);
		break;
	case 6:   // quads
		indexCount = (uint16_t)(count / 2 * 3);
		indices16 = devState->IndexSpace(indexCount);
		switch (gdType)
		{
		case 1: Quads8_00885A00(count, static_cast<const uint8_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 3: Quads16_00885A00(count, static_cast<const uint16_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 5: Quads32_00885A00(count, static_cast<const uint32_t *>(indices), indices16, &minIndex, &maxIndex); break;
		}
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, minIndex, maxIndex - minIndex + 1, vertices, indexCount, indices16);
		break;
	case 7:   // quad strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices16 = devState->IndexSpace(indexCount);
		switch (gdType)
		{
		case 1: QuadStrip8_00885A00(count, static_cast<const uint8_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 3: QuadStrip16_00885A00(count, static_cast<const uint16_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 5: QuadStrip32_00885A00(count, static_cast<const uint32_t *>(indices), indices16, &minIndex, &maxIndex); break;
		}
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, minIndex, maxIndex - minIndex + 1, vertices, indexCount, indices16);
		break;
	case 1:   // triangle strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices16 = devState->IndexSpace(indexCount);
		switch (gdType)
		{
		case 1: StripToList8_00885A00(count, static_cast<const uint8_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 3: StripToList16_00885A00(count, static_cast<const uint16_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 5: StripToList32_00885A00(count, static_cast<const uint32_t *>(indices), indices16, &minIndex, &maxIndex); break;
		}
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, minIndex, maxIndex - minIndex + 1, vertices, indexCount, indices16);
		break;
	case 2:   // triangle fan
		indexCount = (uint16_t)(count * 3 - 6);
		indices16 = devState->IndexSpace(indexCount);
		switch (gdType)
		{
		case 1: FanToList8_00885A00(count, static_cast<const uint8_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 3: FanToList16_00885A00(count, static_cast<const uint16_t *>(indices), indices16, &minIndex, &maxIndex); break;
		case 5: FanToList32_00885A00(count, static_cast<const uint32_t *>(indices), indices16, &minIndex, &maxIndex); break;
		}
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, minIndex, maxIndex - minIndex + 1, vertices, indexCount, indices16);
		break;
	}
	if (hr)
		lastError = MapHR(hr);
}
}  // namespace nSGLDX7
#pragma code_seg()
