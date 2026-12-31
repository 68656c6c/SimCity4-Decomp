#ifndef SC4_IDIRECT3DDEVICE7_H
#define SC4_IDIRECT3DDEVICE7_H

#include "gzcom.h"

namespace nSGLDX7
{
struct D3DVIEWPORT7 { uint32_t x, y, width, height; float minZ, maxZ; };

// IDirect3DDevice7 (slots as in the DirectX 7 SDK; stdcall with explicit this)
class IDirect3DDevice7
{
public:
	virtual long __stdcall QueryInterface(void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall GetCaps(void *) = 0;
	virtual long __stdcall EnumTextureFormats(void *, void *) = 0;
	virtual long __stdcall BeginScene() = 0;
	virtual long __stdcall EndScene() = 0;
	virtual long __stdcall GetDirect3D(void **) = 0;
	virtual long __stdcall SetRenderTarget(void *, uint32_t) = 0;
	virtual long __stdcall GetRenderTarget(void **) = 0;
	virtual long __stdcall Clear(uint32_t count, void *rects, uint32_t flags, uint32_t color, float z, uint32_t stencil) = 0;
	virtual long __stdcall SetTransform(uint32_t type, const float *m) = 0;
	virtual long __stdcall GetTransform(uint32_t type, float *m) = 0;
	virtual long __stdcall SetViewport(const D3DVIEWPORT7 *vp) = 0;
	virtual long __stdcall MultiplyTransform(uint32_t type, const float *m) = 0;
	virtual long __stdcall GetViewport(D3DVIEWPORT7 *vp) = 0;
	virtual long __stdcall SetMaterial(const float *material) = 0;
	virtual long __stdcall GetMaterial(float *material) = 0;
	virtual long __stdcall SetLight(uint32_t index, const void *light) = 0;
	virtual long __stdcall GetLight(uint32_t index, void *light) = 0;
	virtual long __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
	virtual long __stdcall GetRenderState(uint32_t state, uint32_t *value) = 0;
	virtual long __stdcall BeginStateBlock() = 0;
	virtual long __stdcall EndStateBlock(uint32_t *) = 0;
	virtual long __stdcall PreLoad(void *) = 0;
	virtual long __stdcall DrawPrimitive(uint32_t type, uint32_t fvf, void *v, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitive(uint32_t type, uint32_t fvf, void *v, uint32_t count, uint16_t *idx, uint32_t idxCount, uint32_t flags) = 0;
	virtual long __stdcall SetClipStatus(void *) = 0;
	virtual long __stdcall GetClipStatus(void *) = 0;
	virtual long __stdcall DrawPrimitiveStrided(uint32_t, uint32_t, void *, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawIndexedPrimitiveStrided(uint32_t, uint32_t, void *, uint32_t, uint16_t *, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawPrimitiveVB(uint32_t, void *, uint32_t, uint32_t, uint32_t) = 0;
	virtual long __stdcall DrawIndexedPrimitiveVB(uint32_t, void *, uint32_t, uint32_t, uint16_t *, uint32_t, uint32_t) = 0;
	virtual long __stdcall ComputeSphereVisibility(void *, float *, uint32_t, uint32_t, uint32_t *) = 0;
	virtual long __stdcall GetTexture(uint32_t stage, void **tex) = 0;
	virtual long __stdcall SetTexture(uint32_t stage, void *tex) = 0;
	virtual long __stdcall GetTextureStageState(uint32_t stage, uint32_t type, uint32_t *value) = 0;
	virtual long __stdcall SetTextureStageState(uint32_t stage, uint32_t type, uint32_t value) = 0;
	virtual long __stdcall ValidateDevice(uint32_t *) = 0;
	virtual long __stdcall ApplyStateBlock(uint32_t) = 0;
	virtual long __stdcall CaptureStateBlock(uint32_t) = 0;
	virtual long __stdcall DeleteStateBlock(uint32_t) = 0;
	virtual long __stdcall CreateStateBlock(uint32_t, uint32_t *) = 0;
	virtual long __stdcall Load(void *, void *, void *, void *, uint32_t) = 0;
	virtual long __stdcall LightEnable(uint32_t index, int enable) = 0;
};
}  // namespace nSGLDX7

#endif
