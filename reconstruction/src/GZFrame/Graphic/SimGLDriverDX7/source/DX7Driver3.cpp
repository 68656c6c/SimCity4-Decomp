#include "DX7Driver.h"

namespace nSGLDX7
{

#pragma code_seg(".text$00884880")
void cGDriver::TexImage2D(uint32_t target, int32_t level, int32_t internalFormat, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void *pixels)
{
	uint32_t texture = stages[curStage].texture;
	if (width >= 1 && height >= 1 && texture)
	{
		int32_t rowLength = pixelStoreAlign;
		if (!rowLength)
			rowLength = width;
		if (!texMgr->HasTexture(texture))
		{
			cTexMgr *tm = texMgr;
			if (!tm->Init(texture, tm->GetEntry(texture)->flags, internalFormat, width, height, 1))
				goto fail;
		}
		cTexMgr *t = texMgr;
		if (!t->Load(texture, level, 0, 0, width, height, format, type, rowLength, pixels))
			lastError = 3;
		return;
	}
fail:
	lastError = 2;
}
#pragma code_seg(".text$00882FF0")
intptr_t cGDriver::CreateTexture(uint32_t internalFormat, uint32_t width, uint32_t height, uint32_t levels, uint32_t gdTexHintFlags)
{
	uint32_t texture = texMgr->Create();
	cTexMgr *t = texMgr;
	if (!t->Init(texture, gdTexHintFlags, internalFormat, width, height, levels))
		lastError = 3;
	return texture;
}

#pragma code_seg(".text$00883040")
void cGDriver::LoadTextureLevel(uint32_t texture, uint32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels)
{
	devState->Prepare();
	cTexMgr *t = texMgr;
	if (!t->Load(texture, level, x, y, width, height, format, type, stride, pixels))
		lastError = 3;
}
}
#pragma code_seg()
