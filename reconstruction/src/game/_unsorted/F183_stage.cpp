// The Direct3D 7 graphics driver (the Mac build's nSGLDX7::cGDriver; the PC
// namespace name and the member names are inferred). The same cIGZGDriver
// interface as the OpenGL driver; the object has the three extension
// interfaces at +0, +4 and +8, the driver interface at +0xC and the
// reference count at +0x10. Members are listed relative to the driver
// interface (cIGZGDriver is a non-primary base, so its methods take that
// pointer). The Direct3D device is called through a declared vtable.
#include "GLDriver.h"
#include "cRZAutoRefCount.h"
#include <math.h>

namespace nSGLDX7
{
using nSGLGL::cIGZGDriver;
using nSGLGL::cIGZGSnapshotExtension;
using nSGLGL::cIGZGLightingExtension;
using nSGLGL::sGDMode;
using nSGLGL::cGDCombiner;
using nSGLGL::eGDTextureStageCombineScaleParamType;
using nSGLGL::eGDTextureStageCombineScaleParam;
using nSGLGL::eGDTextureStageCombineOperandType;
using nSGLGL::eGDBlend;
using nSGLGL::eGDTextureStageCombineSourceParamType;
using nSGLGL::eGDTextureStageCombineSourceParam;
using nSGLGL::eGDTextureStageCombineParamType;
using nSGLGL::eGDTextureStageCombineModeParam;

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

struct sTexParams { uint32_t wrapS, wrapT, minFilter, magFilter; };

// IDirectDraw7 (only as far as used here)
class IDirectDraw7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall Compact() = 0;
	virtual long __stdcall CreateClipper(uint32_t, void **, void *) = 0;
	virtual long __stdcall CreatePalette(uint32_t, void *, void **, void *) = 0;
	virtual long __stdcall CreateSurface(void *, void **, void *) = 0;
	virtual long __stdcall DuplicateSurface(void *, void **) = 0;
	virtual long __stdcall EnumDisplayModes(uint32_t flags, void *desc, void *context, long (__stdcall *callback)(void *, void *)) = 0;
	virtual long __stdcall EnumSurfaces(uint32_t, void *, void *, void *) = 0;
	virtual long __stdcall FlipToGDISurface() = 0;
	virtual long __stdcall GetCaps(void *, void *) = 0;
	virtual long __stdcall GetDisplayMode(void *) = 0;
	virtual long __stdcall GetFourCCCodes(uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetGDISurface(void **) = 0;
	virtual long __stdcall GetMonitorFrequency(uint32_t *) = 0;
	virtual long __stdcall GetScanLine(uint32_t *) = 0;
	virtual long __stdcall GetVerticalBlankStatus(int *) = 0;
	virtual long __stdcall Initialize(void *) = 0;
	virtual long __stdcall RestoreDisplayMode() = 0;
	virtual long __stdcall SetCooperativeLevel(void *, uint32_t) = 0;
	virtual long __stdcall SetDisplayMode(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
	virtual long __stdcall WaitForVerticalBlank(uint32_t, void *) = 0;
	virtual long __stdcall GetAvailableVidMem(void *, uint32_t *, uint32_t *) = 0;
	virtual long __stdcall GetSurfaceFromDC(void *, void **) = 0;
	virtual long __stdcall RestoreAllSurfaces() = 0;
};
template <class T> class cComPtr
{
public:
	cComPtr() : p(0) {}
	~cComPtr() { if (p) p->Release(); }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	cComPtr &operator=(T *q) { p = q; return *this; }
	T *p;
};

// helper objects owned by the driver
class cTexMgr : public cRZRefCount
{
public:
	cTexMgr();                                       // 0x0088AF30
	uint32_t Create();                               // 0x0088B160
	void Reset();   // 0x0088B0D0
	void InitFormats(IDirectDraw7 *dd, IDirect3DDevice7 *dev, void *list);   // 0x0088B2C0
	void Delete(uint32_t texture);                   // 0x0088ADF0
	bool SetParameter(uint32_t texture, uint32_t paramType, int32_t param);   // 0x0088A610
	bool HasAlpha(uint32_t texture);                 // 0x0088A4F0
	bool GetParams(uint32_t texture, sTexParams *out);   // 0x0088A6B0
	bool IsTexture(uint32_t texture);                // 0x0088A450
	struct sTexObj { char pad_0xad[0x2C]; void *surface; };
	sTexObj *GetEntry(uint32_t texture);             // 0x0088A550
	void SetPriority(uint32_t texture, float priority);   // 0x0088A5A0
	bool Init(uint32_t texture, uint32_t hints, uint32_t format, uint32_t width, uint32_t height, uint32_t levels);   // 0x0088A900
	bool Load(uint32_t texture, int32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels);   // 0x0088ACD0
private:
	char body[0x340];
};

// one texture stage's cached state (0x80 bytes)
struct sStage
{
	uint8_t dirty;           // +0x00
	uint8_t enabled;         // +0x01
	uint8_t flag02;
	uint8_t pad03;
	uint32_t texture;        // +0x04
	uint32_t unknown08;
	uint32_t wrapS, wrapT, minFilter, magFilter;   // +0x0C (texture parameters)
	uint32_t texEnvParam;    // +0x1C
	uint32_t combineChanged; // +0x20
	uint32_t rgbMode;        // +0x24
	uint32_t alphaMode;      // +0x28
	uint32_t rgbSource[3];   // +0x2C
	uint32_t alphaSource[3]; // +0x38
	uint32_t rgbOperand[3];  // +0x44
	uint32_t alphaOperand[3];// +0x50
	uint32_t rgbScale;       // +0x5C
	uint32_t alphaScale;     // +0x60
	uint32_t rest[7];        // +0x64
	sStage();                // 0x00882090
	sStage(const sStage &o) { memcpy(this, &o, sizeof(sStage)); }
	bool Update(uint32_t index, IDirect3DDevice7 *dev, cTexMgr *tm);   // 0x00884320
	void Apply(uint32_t index, IDirect3DDevice7 *dev);   // 0x00884500
	long ApplyRgb(uint32_t stage, IDirect3DDevice7 *dev);     // 0x00882100
	long ApplyAlpha(uint32_t stage, IDirect3DDevice7 *dev);   // 0x00882300
};

inline uint32_t MapHR(long hr) { if (hr == (long)0x887601C2 || hr == 0) return 0; return 1; }
#define CHECK(expr) do { long hr_ = (expr); if (hr_) lastError = MapHR(hr_); } while (0)

struct sRect4 { int32_t l, t, r, b; void Set(int32_t l_, int32_t t_, int32_t r_, int32_t b_) { l = l_; t = t_; r = r_; b = b_; } };

inline void SetRect4(sRect4 *p, int32_t l, int32_t t, int32_t r, int32_t b) { p->l = l; p->t = t; p->r = r; p->b = b; }

template <class T> inline void DevRelease(cComPtr<T> &m) { T *t_ = m.p; if (t_) { m.p = 0; t_->Release(); } }
#define DEVREL(m) DevRelease(m)

#pragma code_seg(".text$00884320")
bool sStage::Update(uint32_t index, IDirect3DDevice7 *dev, cTexMgr *tm)
{
	if (enabled)
	{
		cTexMgr::sTexObj *t = tm->GetEntry(texture);
		if (t && t->surface)
		{
			dev->SetTexture(index, t->surface);
			switch (wrapS)
			{
			case 0:
				dev->SetTextureStageState(index, 0x10, 1);
				break;
			case 1:
				dev->SetTextureStageState(index, 0x10, 2);
				break;
			}
			switch (wrapT)
			{
			case 0:
				dev->SetTextureStageState(index, 0x11, 1);
				dev->SetTextureStageState(index, 0x12, 1);
				break;
			case 1:
				dev->SetTextureStageState(index, 0x11, 2);
				dev->SetTextureStageState(index, 0x12, 1);
				break;
			case 4:
				dev->SetTextureStageState(index, 0x11, 1);
				dev->SetTextureStageState(index, 0x12, 2);
				break;
			case 5:
				dev->SetTextureStageState(index, 0x11, 2);
				dev->SetTextureStageState(index, 0x12, 2);
			case 6:
				dev->SetTextureStageState(index, 0x11, 1);
				dev->SetTextureStageState(index, 0x12, 3);
				break;
			case 7:
				dev->SetTextureStageState(index, 0x11, 2);
				dev->SetTextureStageState(index, 0x12, 3);
				break;
			}
			switch (minFilter)
			{
			case 2:
				dev->SetTextureStageState(index, 0xD, 3);
				break;
			case 3:
				dev->SetTextureStageState(index, 0xD, 1);
				break;
			}
			switch (magFilter)
			{
			case 2:
				dev->SetTextureStageState(index, 0xE, 3);
				break;
			case 3:
				dev->SetTextureStageState(index, 0xE, 1);
				break;
			}
			return true;
		}
	}
	combineChanged = (uint32_t)-1;
	dev->SetTextureStageState(index, 1, 1);
	dev->SetTextureStageState(index, 4, 1);
	return false;
}

#pragma code_seg(".text$00884500")
void sStage::Apply(uint32_t index, IDirect3DDevice7 *dev)
{
	switch (texEnvParam)
	{
	case 0:
		dev->SetTextureStageState(index, 2, 2);
		dev->SetTextureStageState(index, 1, 2);
		dev->SetTextureStageState(index, 5, 2);
		dev->SetTextureStageState(index, 4, 2);
		break;
	case 1:
		dev->SetTextureStageState(index, 1, 4);
		dev->SetTextureStageState(index, 2, 2);
		dev->SetTextureStageState(index, 3, 1);
		if (flag02)
		{
			dev->SetTextureStageState(index, 4, 4);
			dev->SetTextureStageState(index, 5, 2);
			dev->SetTextureStageState(index, 6, 1);
		}
		else
		{
			dev->SetTextureStageState(index, 4, 2);
			dev->SetTextureStageState(index, 5, 1);
		}
		break;
	case 2:
		if (flag02)
		{
			dev->SetTextureStageState(index, 2, 2);
			dev->SetTextureStageState(index, 1, 0xD);
			dev->SetTextureStageState(index, 3, 1);
			dev->SetTextureStageState(index, 4, 3);
			dev->SetTextureStageState(index, 6, 1);
		}
		else
		{
			dev->SetTextureStageState(index, 1, 2);
			dev->SetTextureStageState(index, 2, 2);
			dev->SetTextureStageState(index, 4, 2);
			dev->SetTextureStageState(index, 5, 1);
		}
		break;
	case 3:
		dev->SetTextureStageState(index, 1, 1);
		dev->SetTextureStageState(index, 4, 1);
		break;
	case 4:
	case 5:
		ApplyRgb(index, dev);
		ApplyAlpha(index, dev);
		break;
	}
}
}  // namespace nSGLDX7
#pragma code_seg()
