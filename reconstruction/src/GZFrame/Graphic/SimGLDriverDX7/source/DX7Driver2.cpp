#include "DX7Driver.h"

namespace nSGLDX7
{

extern const uint32_t kTestFunc[];       // 0x00AC44EC

#pragma code_seg(".text$00882C80")
void cGDriver::Clear(uint32_t gdBufferBits)
{
	devState->Prepare();
	uint32_t flags = (((gdBufferBits >> 3) & 0x800) | (gdBufferBits & 0x3000)) >> 11;
	if (!mode.supportsStencilBuffer)
		flags &= ~4u;
	dev->Clear(0, 0, flags, clearColor, clearDepth, clearStencil);
}

#pragma code_seg(".text$00882D50")
void cGDriver::StencilFunc(uint32_t gdTestFunc, int32_t ref, uint32_t mask)
{
	if (mode.supportsStencilBuffer)
	{
		devState->Prepare();
		SetRS(0x3A, mask);
		SetRS(0x38, kTestFunc[gdTestFunc]);
		SetRS(0x39, ref);
	}
	else
		lastError = 3;
}

#pragma code_seg(".text$00883450")
void cGDriver::GenTextures(int32_t count, uint32_t *textures)
{
	for (int32_t i = 0; i < count; i++)
		textures[i] = texMgr->Create();
}

#pragma code_seg(".text$00883480")
void cGDriver::DeleteTextures(int32_t count, const uint32_t *textures)
{
	if (texturesEnabled)
	{
		for (int32_t i = 0; i < count;)
		{
			uint32_t t = textures[i++];
			if (t)
				texMgr->Delete(t);
		}
	}
}

#pragma code_seg(".text$008834C0")
bool cGDriver::IsTexture(uint32_t texture)
{
	return texMgr->IsTexture(texture);
}

#pragma code_seg(".text$008834D0")
void cGDriver::PrioritizeTextures(int32_t count, const uint32_t *textures, const float *priorities)
{
	for (int32_t i = 0; i < count; i++)
		texMgr->SetPriority(textures[i], priorities[i]);
}

#pragma code_seg(".text$00883510")
bool cGDriver::AreTexturesResident(int32_t count, const uint32_t *textures, bool *residences)
{
	for (int32_t i = 0; i < count; i++)
	{
		uint32_t t = textures[i];
		residences[i] = texMgr->IsTexture(t);
	}
	return true;
}

#pragma code_seg(".text$00883760")
void cGDriver::SetViewport()
{
	CHECK(devState->Prepare());
	CHECK(dev->SetViewport(&viewport));
	uint32_t savedMode = matrixMode;
	matrixMode = 1;
	LoadMatrix(matrix);
	matrixMode = savedMode;
}

#pragma code_seg(".text$008837E0")
void cGDriver::SetViewport(int32_t x, int32_t y, int32_t width, int32_t height)
{
	CHECK(devState->Prepare());
	if ((uint32_t)x > viewport.width)
		x = viewport.width;
	if ((uint32_t)y > viewport.height)
		y = viewport.height;
	if ((uint32_t)(x + width) > viewport.width)
		width = viewport.width - x;
	if ((uint32_t)(y + height) > viewport.height)
		height = viewport.height - y;
	D3DVIEWPORT7 vp;
	vp.x = x;
	vp.y = viewport.height - y - height;
	vp.width = width;
	vp.height = height;
	vp.minZ = viewport.minZ;
	vp.maxZ = viewport.maxZ;
	CHECK(dev->SetViewport(&vp));
	uint32_t savedMode = matrixMode;
	matrixMode = 1;
	LoadMatrix(matrix);
	matrixMode = savedMode;
}


}  // namespace nSGLDX7
#pragma code_seg()
