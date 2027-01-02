#include "DX7Driver.h"

namespace nSGLDX7
{

#pragma code_seg(".text$00884750")
void cGDriver::BindTexture(uint32_t gdTextureTarget, uint32_t texture)
{
	if (gdTextureTarget != 0)
	{
		lastError = 1;
		return;
	}
	sTexParams p;
	p.minFilter = 3;
	p.magFilter = 3;
	flag130 = true;
	p.wrapS = 0;
	p.wrapT = 0;
	if (!texMgr->GetParams(texture, &p))
		texMgr->GetParams(0, &p);
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.combineChanged = (uint32_t)-1;
	s.wrapS = p.wrapS;
	s.wrapT = p.wrapT;
	s.minFilter = p.minFilter;
	s.magFilter = p.magFilter;
	s.texture = texture;
	s.flag02 = texMgr->HasAlpha(texture);
}

#pragma code_seg(".text$0088B460")
void BuildQuadListIndices(int vertexCount, uint16_t *indices)
{
	uint16_t i = 0;
	uint16_t v = 0;
	if (vertexCount > 0)
	{
		do
		{
			indices[i] = v;
			indices[i + 1] = v + 1;
			indices[i + 2] = v + 2;
			indices[i + 3] = v;
			indices[i + 4] = v + 2;
			indices[i + 5] = v + 3;
			i += 6;
			v += 4;
		} while (v < vertexCount);
	}
}

// quad strip to triangle list
#pragma code_seg(".text$0088BD20")
uint32_t GDVertexElementSize(uint32_t type)
{
	switch (type)
	{
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		return 0x10;
	case 1:
		return 0x18;
	case 4:
		return 0x20;
	}
	return 0;
}


}  // namespace nSGLDX7
#pragma code_seg()
