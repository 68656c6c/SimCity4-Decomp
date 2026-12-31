#include "DX7Driver.h"

namespace nSGLDX7
{

extern const uint32_t kTestFunc[];       // 0x00AC44EC
extern const uint32_t kBlend[];          // 0x00AC452C
extern const uint32_t kShade[];          // 0x00AC4524
extern const uint32_t kPixelStoreMap[];  // 0x00AC45F4
extern float gIdentityMatrix[16];        // 0x00B542F8
extern const char *gDriverInfoDX7;       // 0x00B54340

uint32_t GDMakeVertexFormat(uint32_t count, intptr_t gdElementTypes);   // 0x008D02C0
uint32_t GDVertexFormatNumElements(uint32_t format, uint32_t elementType);   // 0x008D04F0
uint32_t PackColor(float r, float g, float b, float a);                  // 0x00881AB0

#pragma code_seg(".text$00881EA0")
void cGDriver::MatrixMode(uint32_t gdMatrixTarget)
{
	matrixMode = gdMatrixTarget;
}

#pragma code_seg(".text$00881EB0")
void cGDriver::LoadIdentity()
{
	LoadMatrix(gIdentityMatrix);
}

#pragma code_seg(".text$00881F30")
uint32_t cGDriver::MakeVertexFormat(uint32_t count, intptr_t gdElementTypes)
{
	return GDMakeVertexFormat(count, gdElementTypes);
}

#pragma code_seg(".text$00881F50")
uint32_t cGDriver::VertexFormatNumElements(uint32_t format, uint32_t elementType)
{
	return GDVertexFormatNumElements(format, elementType);
}

#pragma code_seg(".text$00881F70")
void cGDriver::ClearColor(float r, float g, float b, float a)
{
	clearColor = PackColor(r, g, b, a);
}

#pragma code_seg(".text$00881FA0")
void cGDriver::ClearDepth(double depth)
{
	clearDepth = (float)depth;
}

#pragma code_seg(".text$00881FB0")
void cGDriver::ClearStencil(int32_t s)
{
	clearStencil = s;
}

#pragma code_seg(".text$00881FC0")
void cGDriver::PixelStore(uint32_t gdParameter, int32_t param)
{
	if (gdParameter == 0)
		pixelStoreAlign = param;
}

#pragma code_seg(".text$00881FE0")
void cGDriver::GetInteger(uint32_t gdParameter, int32_t *out)
{
	if (kPixelStoreMap[gdParameter] == 0)
		*out = pixelStoreAlign;
}

#pragma code_seg(".text$00882000")
uint32_t cGDriver::GetError()
{
	uint32_t e = lastError;
	lastError = 0;
	return e;
}

#pragma code_seg(".text$00882020")
void cGDriver::TexStage(uint32_t stage)
{
	if (stage >= stageCount)
		lastError = 2;
	else
		curStage = stage;
}

#pragma code_seg(".text$00882050")
void cGDriver::BitBlt(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b)
{
	lastError = 3;
}

#pragma code_seg(".text$00882060")
void cGDriver::StretchBlt(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b)
{
	lastError = 3;
}

#pragma code_seg(".text$00882070")
void cGDriver::BitBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c)
{
	lastError = 3;
}

#pragma code_seg(".text$00882080")
void cGDriver::StretchBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c)
{
	lastError = 3;
}

#pragma code_seg(".text$00882CE0")
void cGDriver::DepthFunc(uint32_t gdTestFunc)
{
	devState->Prepare();
	dev->SetRenderState(0x17, kTestFunc[gdTestFunc]);
}

#pragma code_seg(".text$00882D10")
void cGDriver::ColorMask(bool mask)
{
	devState->Prepare();
}

#pragma code_seg(".text$00882D20")
void cGDriver::DepthMask(bool mask)
{
	devState->Prepare();
	dev->SetRenderState(0xE, mask);
}

#pragma code_seg(".text$00882E00")
void cGDriver::StencilMask(uint32_t mask)
{
	if (mode.supportsStencilBuffer)
	{
		devState->Prepare();
		CHECK(dev->SetRenderState(0x3B, mask));
	}
	else
		lastError = 3;
}

#pragma code_seg(".text$00882F10")
void cGDriver::BlendFunc(uint32_t src, uint32_t dst)
{
	devState->Prepare();
	dev->SetRenderState(0x13, kBlend[src]);
	dev->SetRenderState(0x14, kBlend[dst]);
}

#pragma code_seg(".text$00882FC0")
void cGDriver::ShadeModel(uint32_t gdShade)
{
	devState->Prepare();
	dev->SetRenderState(9, kShade[gdShade]);
}

#pragma code_seg(".text$00883710")
void cGDriver::PolygonOffset(int32_t units)
{
	long hr = devState->Prepare();
	if (hr)
		lastError = MapHR(hr);
	CHECK(dev->SetRenderState(0x2F, units));
}

#pragma code_seg(".text$00884810")
void cGDriver::SetTexture(uint32_t texture, uint32_t stage)
{
	if (texture != stages[stage].texture)
	{
		sStage &s = stages[stage];
		flag130 = false;
		stagesDirty = true;
		s.dirty = 1;
		s.combineChanged = 0xFFFFFFFF;
		s.texture = texture;
		s.flag02 = texMgr->HasAlpha(texture);
	}
}

#pragma code_seg(".text$00884860")
intptr_t cGDriver::GetTexture(uint32_t stage)
{
	return stages[stage].texture;
}

#pragma code_seg(".text$00884960")
void cGDriver::TexEnv(uint32_t target, uint32_t paramType, int32_t param)
{
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.texEnvParam = param;
}

#pragma code_seg(".text$00886380")
bool cGDriver::IsDeviceReady()
{
	return !notReady;
}

#pragma code_seg(".text$00886E00")
uint32_t cGDriver::GetGZCLSID() const
{
	return 0xBADB6906;
}

#pragma code_seg(".text$00886E10")
void cGDriver::GetVideoModeInfo(sGDMode &out)
{
	out = mode;
}

#pragma code_seg(".text$008870A0")
const char *cGDriver::GetDriverInfo() const
{
	return gDriverInfoDX7;
}

}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
