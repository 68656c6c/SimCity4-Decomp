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
typedef long (__stdcall *PFNDIRECTDRAWCREATEEX)(void *guid, void **dd, const void *iid, void *outer);
extern const char kIIDDirectDraw7[16];   // 0x00AED0C0

struct sRect4i { int32_t left, top, right, bottom; };
struct sDDPixelFormat { uint32_t data[8]; };
struct sDDSurfaceDesc2
{
	uint32_t size, flags, height, width;   // +0x00
	uint32_t data10[14];                   // +0x10
	sDDPixelFormat pixelFormat;            // +0x48
	uint32_t caps, caps2, caps3, caps4;    // +0x68
	uint32_t textureStage;                 // +0x78
};
// IDirectDrawSurface7 (slots as in the DirectX 7 SDK)
class IDDSurface7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall AddAttachedSurface(void *) = 0;
	virtual long __stdcall AddOverlayDirtyRect(void *) = 0;
	virtual long __stdcall Blt(const sRect4i *dest, IDDSurface7 *src, const sRect4i *srcRect, uint32_t flags, void *fx) = 0;   // 5
	virtual long __stdcall BltBatch(void *, uint32_t, uint32_t) = 0;
	virtual long __stdcall BltFast(uint32_t, uint32_t, void *, void *, uint32_t) = 0;
	virtual long __stdcall DeleteAttachedSurface(uint32_t, void *) = 0;
	virtual long __stdcall EnumAttachedSurfaces(void *, void *) = 0;
	virtual long __stdcall EnumOverlayZOrders(uint32_t, void *, void *) = 0;
	virtual long __stdcall Flip(void *, uint32_t) = 0;
	virtual long __stdcall GetAttachedSurface(void *, void **) = 0;
	virtual long __stdcall GetBltStatus(uint32_t) = 0;
	virtual long __stdcall GetCaps(void *) = 0;
	virtual long __stdcall GetClipper(void **) = 0;
	virtual long __stdcall GetColorKey(uint32_t, void *) = 0;
	virtual long __stdcall GetDC(void **) = 0;
	virtual long __stdcall GetFlipStatus(uint32_t) = 0;
	virtual long __stdcall GetOverlayPosition(long *, long *) = 0;
	virtual long __stdcall GetPalette(void **) = 0;
	virtual long __stdcall GetPixelFormat(sDDPixelFormat *) = 0;   // 21
	virtual long __stdcall GetSurfaceDesc(sDDSurfaceDesc2 *) = 0;  // 22
	virtual long __stdcall Initialize(void *, void *) = 0;
	virtual long __stdcall IsLost() = 0;                          // 24
	virtual long __stdcall Lock(void *, void *, uint32_t, void *) = 0;
	virtual long __stdcall ReleaseDC(void *) = 0;
	virtual long __stdcall Restore() = 0;                         // 27
	virtual long __stdcall SetClipper(void *) = 0;
};
// IDirect3D7 (only as far as used here)
class IDirect3D7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall EnumDevices(void *, void *) = 0;
	virtual long __stdcall CreateDevice(const void *, void *, void **) = 0;
	virtual long __stdcall CreateVertexBuffer(void *, void **, uint32_t) = 0;
	virtual long __stdcall EnumZBufferFormats(const void *, void *, void *) = 0;
	virtual long __stdcall EvictManagedTextures() = 0;
};

void RZMemSet(void *dest, uint8_t value, uint32_t size);   // 0x0090FFB1

inline uint32_t MapHR(long hr) { if (hr == (long)0x887601C2 || hr == 0) return 0; return 1; }
#define CHECK(expr) do { long hr_ = (expr); if (hr_) lastError = MapHR(hr_); } while (0)

struct sRect4 { int32_t l, t, r, b; void Set(int32_t l_, int32_t t_, int32_t r_, int32_t b_) { l = l_; t = t_; r = r_; b = b_; } };

inline void SetRect4(sRect4 *p, int32_t l, int32_t t, int32_t r, int32_t b) { p->l = l; p->t = t; p->r = r; p->b = b; }

// The DirectDraw/Direct3D setup object of the Direct3D 7 driver (class and member
// names inferred; object size 0x48, vtable 0x00AC5060): it loads ddraw.dll, makes
// the DirectDraw object, the Direct3D object, the front/back/depth surfaces and
// the device. Interface at +0, cRZRefCount at +4.
extern const uint32_t kGuidTnLDevice[4];   // 0x00AED080
extern const uint32_t kGuidHalDevice[4];   // 0x00AED090

struct sGuid { uint32_t d[4]; };
extern const sGuid kGuidRgbDevice;   // 0x00AED070
struct sD3DDeviceDesc
{
	uint32_t caps;           // +0x00
	char pad_0xad04[0x70];
	uint32_t unknown74;      // +0x74
	char pad_0xad78[0x4C];
	sGuid guid;              // +0xC4
	char pad_0xadd4[0x18];
};

class IDDClipper
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall GetClipList(void *, void *, uint32_t *) = 0;
	virtual long __stdcall GetHWnd(void **) = 0;
	virtual long __stdcall Initialize(void *, uint32_t) = 0;
	virtual long __stdcall IsClipListChanged(int *) = 0;
	virtual long __stdcall SetClipList(void *, uint32_t) = 0;
	virtual long __stdcall SetHWnd(uint32_t, HWND) = 0;
};

class cIDXContext : public cIGZUnknown
{
public:
	virtual IDirectDraw7 *GetDirectDraw() = 0;
	virtual IDirect3D7 *GetDirect3D() = 0;
	virtual IDirect3DDevice7 *GetDevice() = 0;
	virtual IDDSurface7 *GetFrontSurface() = 0;
	virtual IDDSurface7 *GetDepthSurface() = 0;
	virtual long CreateSurfaces() = 0;
	virtual void ReleaseSurfaces() = 0;
	virtual long Present(long flags) = 0;
	virtual long RestoreAll() = 0;
};

class cDXContext : public cIDXContext, public cRZRefCount
{
public:
	cDXContext();
	virtual ~cDXContext();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual IDirectDraw7 *GetDirectDraw();
	virtual IDirect3D7 *GetDirect3D();
	virtual IDirect3DDevice7 *GetDevice();
	virtual IDDSurface7 *GetFrontSurface();
	virtual IDDSurface7 *GetDepthSurface();
	virtual long CreateSurfaces();
	virtual void ReleaseSurfaces();
	virtual long Present(long flags);
	virtual long RestoreAll();
	long Init();                                  // 0x0088BEC0
	long Setup(int32_t deviceChoice, bool fullscreen, bool unknown, HWND hwnd, int32_t a5, int32_t a6, int32_t w, int32_t h);   // 0x0088BF50
private:
	IDirectDraw7 *dd;        // +0x0C
	IDirect3D7 *d3d;         // +0x10
	IDirect3DDevice7 *device;   // +0x14
	IDDSurface7 *front;      // +0x18
	IDDSurface7 *back;       // +0x1C
	IDDSurface7 *depth;      // +0x20
	HMODULE ddrawModule;     // +0x24
	HWND window;             // +0x28
	bool unknown2C, unknown2D, unknown2E, unknown2F, unknown30;
	int32_t deviceChoice;    // +0x34
	int32_t unknown38, unknown3C, width, height;   // +0x38..+0x44
};

#pragma code_seg(".text$0088BD70")
bool cDXContext::QueryInterface(uint32_t iid, void **out)
{
	switch (iid)
	{
	case 0x49D3D984:
		*out = this;
		break;
	case 1:
		*out = this;
		break;
	default:
		return false;
	}
	AddRef();
	return true;
}

#pragma code_seg(".text$0088C4E0")
cDXContext::cDXContext()
	: dd(NULL), d3d(NULL), device(NULL), front(NULL), back(NULL), depth(NULL), ddrawModule(NULL),
	  unknown2C(false), unknown2E(false), unknown2F(false)
{
	unknown2D = true;
}

#pragma code_seg(".text$0088C540")
cDXContext::~cDXContext()
{
	static_cast<cIDXContext *>(this)->ReleaseSurfaces();
	if (d3d)
	{
		d3d->Release();
		d3d = NULL;
	}
	if (dd)
	{
		dd->Release();
		dd = NULL;
	}
	if (ddrawModule)
	{
		FreeLibrary(ddrawModule);
		ddrawModule = NULL;
	}
}

#pragma code_seg(".text$005BE3E0")
uint32_t cDXContext::AddRef()
{
	return cRZRefCount::AddRef();
}

#pragma code_seg(".text$005BE3F0")
uint32_t cDXContext::Release()
{
	return cRZRefCount::Release();
}

#pragma code_seg(".text$0088BDB0")
long __stdcall CaptureAttachedSurface(IDDSurface7 *surface, void *desc, IDDSurface7 **out)
{
	*out = surface;
	return 0;
}

#pragma code_seg(".text$0088BDC0")
long __stdcall CopyZBufferFormat(const sDDPixelFormat *format, sDDPixelFormat *out)
{
	*out = *format;
	return 0;
}

#pragma code_seg(".text$0088C3A0")
void cDXContext::ReleaseSurfaces()
{
	if (device)
	{
		device->Release();
		device = NULL;
	}
	if (back)
	{
		back->Release();
		back = NULL;
	}
	if (front)
	{
		front->Release();
		front = NULL;
	}
	if (depth)
	{
		depth->Release();
		depth = NULL;
	}
	if (dd && unknown2F)
		unknown2F = false;
}

#pragma code_seg(".text$0088C4D0")
long cDXContext::RestoreAll()
{
	return dd->RestoreAllSurfaces();
}

#pragma code_seg(".text$0088C400")
long cDXContext::Present(long flags)
{
	if (unknown2C)
		return front->Flip(NULL, flags);
	if (unknown2E)
	{
		RECT client;
		GetClientRect(window, &client);
		if (client.top == client.bottom || client.left == client.right)
			return 0x887601C2;
		ClientToScreen(window, (POINT *)&client.left);
		ClientToScreen(window, (POINT *)&client.right);
		long hr = front->Blt((const sRect4i *)&client, back, NULL, 0x1000200, NULL);
		if (hr < 0)
			hr = front->Blt((const sRect4i *)&client, back, NULL, 0x1000000, NULL);
		return hr;
	}
	return flags;
}

#pragma code_seg(".text$0088BDE0")
long __stdcall PickBestDevice(const char *, const char *, const sD3DDeviceDesc *device, sD3DDeviceDesc *best)
{
	if (best->unknown74)
	{
		int a = 0;
		if (device->caps & 0x10000)
			a = 1000;
		if (device->caps & 0x80000)
			a += 1000;
		int b = 0;
		if (best->caps & 0x10000)
			b = 1000;
		if (best->caps & 0x80000)
			b += 1000;
		if (a <= b)
			return 1;
	}
	memcpy(best, device, sizeof(sD3DDeviceDesc));
	return 1;
}

#pragma code_seg(".text$0088BE40")
long __stdcall PickDeviceByGuid(const char *, const char *, const sD3DDeviceDesc *device, sD3DDeviceDesc *best)
{
	if (memcmp(&device->guid, kGuidHalDevice, 16) == 0)
	{
		if (!best->unknown74 || memcmp(&best->guid, kGuidTnLDevice, 16) != 0)
			memcpy(best, device, sizeof(sD3DDeviceDesc));
	}
	if (memcmp(&device->guid, kGuidTnLDevice, 16) == 0)
		memcpy(best, device, sizeof(sD3DDeviceDesc));
	return 1;
}

#pragma code_seg(".text$0088BEC0")
long cDXContext::Init()
{
	ddrawModule = LoadLibraryA("DDRAW.DLL");
	if (ddrawModule)
	{
		PFNDIRECTDRAWCREATEEX create = (PFNDIRECTDRAWCREATEEX)GetProcAddress(ddrawModule, "DirectDrawCreateEx");
		if (create)
		{
			long hr = create(NULL, (void **)&dd, kIIDDirectDraw7, NULL);
			if (hr < 0)
				return hr;
			uint32_t caps[0x17c / 4];
			RZMemSet(caps, 0, sizeof(caps));
			caps[0] = sizeof(caps);
			if (dd->GetCaps(caps, NULL) >= 0 && (caps[1] & 1))
				return 0;
		}
	}
	return 0x80004005;
}

#pragma code_seg(".text$0088C5A0")
long CreateDXContext(cDXContext **out)
{
	cDXContext *ctx = new cDXContext;
	if (!ctx)
		return 0x8007000E;
	long hr = ctx->Init();
	if (hr < 0)
	{
		delete ctx;
		ctx = NULL;
	}
	*out = ctx;
	return hr;
}

#pragma code_seg(".text$0088C5F0")
long CreateDXContextEx(int32_t choice, bool fullscreen, bool flag, HWND hwnd, int32_t a5, int32_t a6, int32_t w, int32_t h, cDXContext **out)
{
	cDXContext *ctx = new cDXContext;
	if (!ctx)
		return 0x8007000E;
	long hr = ctx->Setup(choice, fullscreen, flag, hwnd, a5, a6, w, h);
	if (hr < 0)
	{
		delete ctx;
		ctx = NULL;
	}
	*out = ctx;
	return hr;
}

#pragma code_seg(".text$0088BFC0")
long cDXContext::CreateSurfaces()
{
	ReleaseSurfaces();
	long hr;
	if (unknown30)
		hr = dd->SetCooperativeLevel(window, 0x11);
	else
		hr = dd->SetCooperativeLevel(window, 8);
	if (hr < 0)
		return hr;
	if (unknown30)
	{
		hr = dd->SetDisplayMode(width, height, unknown38, 0, 0);
		if (hr < 0)
			return hr;
		unknown2F = true;
	}
	sD3DDeviceDesc best;
	best.unknown74 = 0;
	switch (deviceChoice)
	{
	case -1:
		hr = d3d->EnumDevices((void *)PickBestDevice, &best);
		break;
	case -3:
		best.guid = kGuidRgbDevice;
		best.caps = 0;
		best.unknown74 = 0x10;
		goto selected;
	case -4:
		hr = d3d->EnumDevices((void *)PickDeviceByGuid, &best);
		break;
	}
	if (hr < 0)
		return hr;
selected:
	sDDSurfaceDesc2 desc = { 0x7c };
	int backCount;
	if (unknown2D && unknown30)
	{
		backCount = unknown3C;
		for (;;)
		{
			if (backCount)
			{
				desc.flags = 0x21;
				desc.caps = 0x2218;
				desc.data10[1] = backCount;
			}
			else
			{
				desc.flags = 1;
				desc.caps = 0x2200;
			}
			hr = dd->CreateSurface(&desc, (void **)&front, NULL);
			if (hr >= 0)
				break;
			if (--backCount < 0)
				return hr;
		}
		front->Flip(NULL, 0);
		front->Flip(NULL, 0);
		front->Flip(NULL, 0);
		if (backCount)
		{
			hr = front->EnumAttachedSurfaces(&back, (void *)CaptureAttachedSurface);
			if (hr < 0)
				return hr;
			if (!back)
				return 0x80004005;
		}
		else
			back = front;
		back->AddRef();
		unknown2C = backCount > 0;
	}
	else
	{
		desc.flags = 1;
		desc.caps = 0x200;
		hr = dd->CreateSurface(&desc, (void **)&front, NULL);
		if (hr < 0)
			return hr;
		desc.width = width;
		desc.height = height;
		desc.flags = 7;
		desc.caps = 0x2040;
		hr = dd->CreateSurface(&desc, (void **)&back, NULL);
		if (hr < 0)
			return hr;
		unknown2E = true;
	}
	if (!unknown30)
	{
		IDDClipper *clipper;
		hr = dd->CreateClipper(0, (void **)&clipper, NULL);
		if (hr < 0)
			return hr;
		clipper->SetHWnd(0, window);
		front->SetClipper(clipper);
		clipper->Release();
	}
	desc.flags = 0x1007;
	desc.caps = 0x20000;
	desc.width = width;
	desc.height = height;
	desc.pixelFormat.data[0] = 0;
	if (!(best.caps & 0x80000))
		desc.caps = 0x20800;
	hr = d3d->EnumZBufferFormats(&best.guid, (void *)CopyZBufferFormat, &desc.pixelFormat);
	if (hr < 0)
		return hr;
	if (!desc.pixelFormat.data[0])
		return 0x80004005;
	hr = dd->CreateSurface(&desc, (void **)&depth, NULL);
	if (hr < 0)
		return hr;
	hr = back->AddAttachedSurface(depth);
	if (hr < 0)
	{
		depth->Release();
		depth = NULL;
		return hr;
	}
	desc.size = 0x7c;
	hr = dd->GetDisplayMode(&desc);
	if (hr < 0)
		return hr;
	if (desc.pixelFormat.data[3] <= 8)
		return 0x88760078;
	hr = d3d->CreateDevice(&best.guid, back, (void **)&device);
	if (hr < 0)
		return hr;
	D3DVIEWPORT7 vp;
	vp.x = 0;
	vp.y = 0;
	vp.width = width;
	vp.height = height;
	vp.minZ = 0.0f;
	vp.maxZ = 1.0f;
	hr = device->SetViewport(&vp);
	return hr >= 0 ? 0 : hr;
}

}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
