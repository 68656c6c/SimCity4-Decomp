#ifndef SC4_DX7DRIVER_H
#define SC4_DX7DRIVER_H
// The Direct3D 7 graphics driver (the Mac build's nSGLDX7::cGDriver; the PC
// namespace name and the member names are inferred). The same cIGZGDriver
// interface as the OpenGL driver; the object has the three extension
// interfaces at +0, +4 and +8, the driver interface at +0xC and the
// reference count at +0x10. Members are listed relative to the driver
// interface (cIGZGDriver is a non-primary base, so its methods take that
// pointer). The Direct3D device is called through a declared vtable.
#include "GLDriver.h"
#include "cRZAutoRefCount.h"
#include "IDirect3DDevice7.h"
#include "IDirectDraw7.h"
#include "sStage.h"
#include <math.h>

namespace nSGLDX7
{
using nSGLGL::cIGZGLightingExtension;

struct D3DMATERIAL7 { float diffuse[4], ambient[4], specular[4], emissive[4]; float power; };

struct sTexParams { uint32_t wrapS, wrapT, minFilter, magFilter; };

template <class T> class cComPtr
{
public:
	cComPtr() : p(0) {}
	~cComPtr() { if (p) p->Release(); }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	cComPtr &operator=(T *q)   // out of line: 0x00886EF0
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	void Clear()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
	}
	// for functions that return an interface: releases the current object first
	T **Out() { Clear(); return &p; }
	T *p;
};

// helper objects owned by the driver
class cGDriver;
class IDirect3D7;
// queues draws into the driver's vertex buffers
class cPrimitiveManager
{
public:
	cPrimitiveManager();                                     // 0x00889D80
	virtual long QueryInterface(uint32_t, void **);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t V3(uint32_t);   // slot 3; these are the functions of cIDevState.h (vtable 0x00AC4F10)
	virtual uint32_t GetField10(uint32_t index);   // 0x00889780
	virtual uint32_t GetField0C(uint32_t index);   // 0x008897A0
	virtual void *Lock(uint32_t index, uint32_t count);   // 0x0088A1F0
	virtual void *Alloc(uint32_t index, uint32_t count);   // 0x008897C0
	virtual void ReleaseVertices(uint32_t index);   // 0x00889AC0
	virtual void DrawPrims(uint32_t index, uint32_t prim);   // 0x00889820
	virtual void DrawPrimsIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx);   // 0x00889870
	virtual void RecreateAll();   // 0x008898D0
	long Prepare();                                  // 0x00889DE0
	void Reset();   // 0x0088A1A0
	void Init(cGDriver *driver, IDirectDraw7 *dd, IDirect3D7 *d3d, IDirect3DDevice7 *dev);   // 0x0088A2B0
	void SetDevices(cGDriver *driver, IDirect3D7 *d3d, IDirect3DDevice7 *dev);   // 0x00889260
	void Release2();   // 0x00889B60
	long QueueVersionA(uint32_t format, uint32_t d3dPrimType, uint32_t stride, uint32_t firstVertex, uint32_t vertexCount,
		const void *vertices, uint32_t indexCount, const uint16_t *indices);   // 0x0088A230 (jumps to 0x00889E00)
	uint16_t *GetIndices(uint32_t count);   // 0x0088A240
	bool HasDirect3D() const { return d3d != 0; }
private:
	char unknown_0x04[0xC];
	IDirect3D7 *d3d;   // +0x10
	char unknown_0x14[0x2C];
};
struct sTexInfo { char pad_0x00[0x18]; uint32_t flags; };
class cTexMgr : public cRZRefCount
{
public:
	cTexMgr();                                       // 0x0088AF30
	uint32_t Create();                               // 0x0088B160
	void Reset();   // 0x0088B0D0
	void ReleaseAll();   // 0x0088A400
	void SetDevice(IDirect3DDevice7 *dev);   // 0x0088AC40
	void InitFormats(IDirectDraw7 *dd, IDirect3DDevice7 *dev, void *list);   // 0x0088B2C0
	void Delete(uint32_t texture);                   // 0x0088ADF0
	bool SetParameter(uint32_t texture, uint32_t paramType, int32_t param);   // 0x0088A610
	bool HasAlpha(uint32_t texture);                 // 0x0088A4F0
	bool GetParams(uint32_t texture, sTexParams *out);   // 0x0088A6B0
	bool IsTexture(uint32_t texture);                // 0x0088A450
	bool HasTexture(uint32_t texture);               // 0x0088A490
	sTexInfo *GetEntry(uint32_t texture);            // 0x0088A550
	void SetPriority(uint32_t texture, float priority);   // 0x0088A5A0
	bool Init(uint32_t texture, uint32_t hints, uint32_t format, uint32_t width, uint32_t height, uint32_t levels);   // 0x0088A900
	bool Load(uint32_t texture, int32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels);   // 0x0088ACD0
private:
	char body[0x340];
};

// one video mode as the driver lists it (sGDMode plus a pixel-format word)
struct sDXMode
{
	sGDMode mode;
	uint32_t unknown34;
};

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

// one buffer region (0x1C bytes; id -1 = free slot)
struct sRegion
{
	int32_t id;
	uint32_t type;
	IDDSurface7 *surface;
	uint32_t u0C, u10;
	int32_t width, height;
};

// a Direct3D 7 light (D3DLIGHT7, 0x68 bytes); the default is what the
// out-of-line constructor at 0x00883EC0 sets up
struct sLight7
{
	sLight7();
	uint32_t type;
	float diffuse[4];      // +0x04
	float specular[4];     // +0x14
	float ambient[4];      // +0x24
	float position[3];     // +0x34
	float direction[3];    // +0x40
	float range;           // +0x4C
	float falloff;         // +0x50
	float attenuation[3];  // +0x54
	float theta;           // +0x60
	float phi;             // +0x64
};
// the driver's lights; the game's resize takes the value by reference
class cLightVector : public std::vector<sLight7>
{
public:
	void resize(size_type newSize, const sLight7 &value)
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
};

// The DirectDraw and Direct3D objects of the driver: the interface cIDXContext of cDXContext (DX7Context.cpp, vtable 0x00AC5060).
class IUnkT
{
public:
	virtual uint32_t QueryInterfaceT(uint32_t, void **);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual IDirectDraw7 *GetDirectDraw();
	virtual IDirect3D7 *GetDirect3D();
	virtual IDirect3DDevice7 *GetDevice();
	virtual IDDSurface7 *GetFrontSurface();
	virtual IDDSurface7 *GetDepthSurface();
	virtual long CreateSurfaces();
	virtual void ShutdownDevice();
	virtual long UpdateFrame(long flags);   // slot 10, 0x0088C400 pops 4
	virtual long RestoreAll();
};
typedef const void *voidcp;

extern const uint32_t kEnable[];         // 0x00AC45DC

// 0x887601C2 is DDERR_SURFACELOST, which is not an error for the caller
inline uint32_t MapHR(long hr) { if (hr == (long)0x887601C2 || hr == 0) return 0; return 1; }
#define CHECK(expr) do { long hr_ = (expr); if (hr_) lastError = MapHR(hr_); } while (0)

struct sRect4 { int32_t l, t, r, b; void Set(int32_t l_, int32_t t_, int32_t r_, int32_t b_) { l = l_; t = t_; r = r_; b = b_; } };

inline void SetRect4(sRect4 *p, int32_t l, int32_t t, int32_t r, int32_t b) { p->l = l; p->t = t; p->r = r; p->b = b; }

// D3DDEVICEDESC7 (0xEC bytes), only as far as used here
struct sDevCaps
{
	uint32_t devCaps;                 // +0x00
	char pad_0x04[0x44];
	uint32_t zCmpCaps;                // +0x48, of the triangles (as the next two)
	char pad_0x4C[0x14];
	uint32_t texFilterCaps;           // +0x60
	char pad_0x64[0x48];
	uint32_t stencilCaps;             // +0xAC
	char pad_0xB0[8];
	uint16_t textureBlendStages;      // +0xB8
	uint16_t simultaneousTextures;    // +0xBA
	char pad_0xBC[0x1C];
	uint32_t vertexProcessingCaps;    // +0xD8
	char pad_0xDC[0x10];
};
class cStageVector : public std::vector<sStage> { public: void resize(size_type n); };   // 0x00888670
long __stdcall EnumModesCallback(void *desc, void *context);   // 0x008882F0
class cGDriver : public cIGZGBufferRegionExtension, public cIGZGSnapshotExtension,
	public cIGZGLightingExtension, public cIGZGDriver, public cRZRefCount
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool BufferRegionEnabled();
	virtual uint32_t NewBufferRegion(uint32_t gdRegionType);
	virtual bool DeleteBufferRegion(uint32_t region);
	virtual bool ReadBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t, int32_t);
	virtual bool DrawBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t xDest, int32_t yDest);
	virtual bool IsBufferRegion(uint32_t region);
	virtual bool CanDoPartialRegionWrites();
	virtual bool CanDoOffsetReads();
	virtual cIGZBuffer *CopyColorBuffer(int32_t x, int32_t y, int32_t width, int32_t height, cIGZBuffer *out);
	virtual void EnableLighting(bool enable);
	virtual void EnableLight(uint32_t light, bool enable);
	virtual void LightModelAmbient(float r, float g, float b, float a);
	virtual void LightColor(uint32_t light, uint32_t gdLightParam, const float *params);
	virtual void LightColor(uint32_t light, const float *ambient, const float *diffuse, const float *specular);
	virtual void MaterialColor(uint32_t gdMaterialParam, const float *params);
	virtual void MaterialColor(const float *ambient, const float *diffuse, const float *specular, const float *emission, float shininess);
	virtual void Unused08(uint32_t, uint32_t);
	virtual void Unused09(uint32_t, uint32_t);
	virtual void DrawArrays(uint32_t gdPrimType, int32_t first, int32_t count);
	virtual uint32_t MakeVertexFormat(uint32_t count, eGDElementType *gdElementTypes);
	virtual uint32_t MakeVertexFormat(uint32_t gdVertexFormat);
	virtual uint32_t VertexFormatStride(uint32_t gdVertexFormat) const;
	virtual uint32_t VertexFormatNumElements(uint32_t format, uint32_t elementType) const;
	virtual void DrawElements(uint32_t gdPrimType, int32_t count, uint32_t gdType, const void *indices);
	virtual void InterleavedArrays(uint32_t gdVertexFormat, int32_t stride, const void *pointer);
	virtual uint32_t VertexFormatElementOffset(uint32_t format, uint32_t elementType, uint32_t index) const;
	virtual void Clear(uint32_t gdBufferBits);
	virtual void ClearColor(float r, float g, float b, float a);
	virtual void ClearDepth(double depth);
	virtual void ClearStencil(int32_t s);
	virtual void ColorMask(bool mask);
	virtual void DepthFunc(uint32_t gdTestFunc);
	virtual void DepthMask(bool mask);
	virtual void StencilFunc(uint32_t gdTestFunc, int32_t ref, uint32_t mask);
	virtual void StencilMask(uint32_t mask);
	virtual void StencilOp(uint32_t fail, uint32_t zfail, uint32_t zpass);
	virtual void BlendFunc(uint32_t src, uint32_t dst);
	virtual void AlphaFunc(uint32_t gdTestFunc, float ref);
	virtual void ShadeModel(uint32_t gdShade);
	virtual void BindTexture(uint32_t gdTextureTarget, uint32_t texture);
	virtual void TexImage2D(uint32_t target, int32_t level, int32_t internalFormat, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void *pixels);
	virtual void PixelStore(uint32_t gdParameter, int32_t param);
	virtual void TexEnv(uint32_t target, uint32_t paramType, int32_t param);
	virtual void TexEnv(uint32_t target, uint32_t paramType, const float *params);
	virtual void TexParameter(uint32_t target, uint32_t paramType, int32_t param);
	virtual void Fog(uint32_t paramType, uint32_t param);
	virtual void Fog(uint32_t paramType, const float *params);
	virtual void ColorMultiplier(float r, float g, float b);
	virtual void AlphaMultiplier(float a);
	virtual void EnableVertexColors(bool ambient, bool diffuse);
	virtual void GenTextures(int32_t count, uint32_t *textures);
	virtual void DeleteTextures(int32_t count, const uint32_t *textures);
	virtual bool IsTexture(uint32_t texture);
	virtual void PrioritizeTextures(int32_t count, const uint32_t *textures, const float *priorities);
	virtual bool AreTexturesResident(int32_t count, const uint32_t *textures, bool *residences);
	virtual void MatrixMode(uint32_t gdMatrixTarget);
	virtual void LoadMatrix(const float *m);
	virtual void LoadIdentity();
	virtual void Flush();
	virtual void Enable(uint32_t gdDriverState);
	virtual void Disable(uint32_t gdDriverState);
	virtual bool IsEnabled(uint32_t gdDriverState);
	virtual void GetBoolean(uint32_t gdParameter, bool *out);
	virtual void GetInteger(uint32_t gdParameter, int32_t *out);
	virtual void GetFloat(uint32_t gdParameter, float *out);
	virtual uint32_t GetError();
	virtual void TexStage(uint32_t stage);
	virtual void TexStageCoord(uint32_t gdTexCoordSource);
	virtual void TexStageMatrix(const float *m, uint32_t a, uint32_t b, uint32_t gdTexMatFlags);
	virtual void TexStageCombine(eGDTextureStageCombineParamType type, eGDTextureStageCombineModeParam param);
	virtual void TexStageCombine(eGDTextureStageCombineSourceParamType type, eGDTextureStageCombineSourceParam param);
	virtual void TexStageCombine(eGDTextureStageCombineOperandParamType type, eGDBlend param);
	virtual void TexStageCombine(eGDTextureStageCombineScaleParamType type, eGDTextureStageCombineScaleParam param);
	virtual void SetTexture(uint32_t texture, uint32_t stage);
	virtual intptr_t GetTexture(uint32_t stage) const;
	virtual intptr_t CreateTexture(uint32_t internalFormat, uint32_t width, uint32_t height, uint32_t levels, uint32_t gdTexHintFlags);
	virtual void LoadTextureLevel(uint32_t texture, uint32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels);
	virtual void SetCombiner(const cGDCombiner &combiner, uint32_t stage);
	virtual uint32_t CountVideoModes() const;
	virtual void GetVideoModeInfo(uint32_t index, sGDMode &mode);
	virtual void GetVideoModeInfo(sGDMode &mode);
	virtual void SetVideoMode(int32_t index, void *window, bool a, bool b);
	virtual void PolygonOffset(uint32_t units);
	virtual void BitBlt(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b);
	virtual void StretchBlt(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b);
	virtual void BitBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c);
	virtual void StretchBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c);
	virtual void BitBltAlphaModulate(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c);
	virtual void StretchBltAlphaModulate(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool a, const void *b, uint32_t c);
	virtual void SetViewport();
	virtual void SetViewport(int32_t x, int32_t y, int32_t width, int32_t height);
	virtual void GetViewport(int32_t rect[4]);
	virtual const char *GetDriverInfo() const;
	virtual uint32_t GetGZCLSID() const;
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool IsDeviceReady();
	virtual bool Punt(uint32_t code, void *data);
public:
	cGDriver();
	virtual ~cGDriver();
	virtual uint32_t Destroy();
	virtual bool ClearBufferRegions();
	void InitViewport();       // 0x00888A30
	void ShutdownDriver();   // 0x008880F0
	void SetClientRect(const sRect4 *r);   // 0x00886DB0
	void ReleaseAll();   // 0x008870B0
	void BeginScene();   // 0x008871C0
	void EndScene();   // 0x00887260
	void InitRenderStates();   // 0x008872A0
	int RefreshWindow(HWND window, int unused);   // 0x008875C0
	bool FindTextureFormat(uint32_t unused, uint32_t format, bool *found);   // 0x00888590
	void MoveWindowRect(int x, int y);   // 0x00886E90
	void FillModeCaps(sDevCaps desc, sDXMode *mode);   // 0x00886E30
	void ReleaseDeviceResources();   // 0x008881D0
	bool EnumModeCaps(void *list);   // 0x008886E0
	bool ResetDevice();   // 0x00888E10
	bool CreateDevice();   // 0x00887A10
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);   // 0x008877A0
	long CreateContext();   // 0x008876C0
	void FlushStages();   // 0x00885DD0
	friend long __stdcall EnumModesCallback(void *desc, void *context);

protected:
	// EndScene (0x00887260) as SetVideoMode has it inline
	void EndSceneInl() { if (b254 && dev) { long hr = dev->EndScene(); if (hr) lastError = MapHR(hr); b254 = false; } }
	void SetRS(uint32_t state, uint32_t value) { long hr = dev->SetRenderState(state, value); if (hr) lastError = MapHR(hr); }
	__forceinline void SetRSF(uint32_t state, uint32_t value) { long hr = dev->SetRenderState(state, value); if (hr) lastError = MapHR(hr); }
	__forceinline void SetEn(uint32_t state, uint32_t value) { long hr = dev->SetRenderState(kEnable[state], value); lastError = MapHR(hr); }

	cRZAutoRefCount<cTexMgr> texMgr;   // +0xC
	cRZAutoRefCount<cPrimitiveManager> devState;   // +0x10
	sDevCaps deviceCaps;   // +0x14
	std::vector<sDXMode> videoModes;   // +0x100
	uint32_t unknown10C;   // +0x10C
	uint32_t lastError;   // +0x110
	uint32_t curStage;   // +0x114
	uint32_t stageCount;   // +0x118
	cStageVector stages;   // +0x11C
	bool stagesDirty;   // +0x128
	char pad_0x129[0x3];
	uint32_t unknown12C;   // +0x12C
	bool flag130;   // +0x130
	char pad_0x131[0x3];
	uint32_t pixelStoreAlign;   // +0x134
	WNDPROC prevProc;   // +0x138
	float f13C;   // +0x13C
	float f140;   // +0x140
	float matrix[16];   // +0x144
	uint32_t clearColor;   // +0x184
	float clearDepth;   // +0x188
	uint32_t clearStencil;   // +0x18C
	RECT viewportRect;   // +0x190
	RECT windowRect;   // +0x1A0, the client area on the screen (0x00888E10)
	uint32_t vertexFormat;   // +0x1B0
	uint32_t vertexStride;   // +0x1B4
	uint32_t vertexFormatSize;   // +0x1B8
	uint32_t unknown1BC;   // +0x1BC
	bool arraysDirty;   // +0x1C0
	bool unknown1C1;   // +0x1C1
	bool unknown1C2;   // +0x1C2
	char pad_0x1C3[0x1];
	voidcp vertexPointer;   // +0x1C4
	uint32_t modeCount;   // +0x1C8
	uint32_t unknown1CC;   // +0x1CC
	bool unknown1D0;   // +0x1D0
	char pad_0x1D1[0x3];
	sGDMode mode;   // +0x1D4
	uint32_t matrixMode;   // +0x208
	uint32_t unknown20C;   // +0x20C
	cComPtr<IDirectDraw7> dd;   // +0x210
	cComPtr<IDirect3D7> d3d;   // +0x214
	cComPtr<IDirect3DDevice7> dev;   // +0x218
	cComPtr<IDDSurface7> frontSurface;   // +0x21C (0x00884BA0 stores slot 6 of thisPtr)
	cComPtr<IDDSurface7> surfA;   // +0x220
	cComPtr<IDDSurface7> surfB;   // +0x224
	cComPtr<IDDSurface7> surfC;   // +0x228
	D3DVIEWPORT7 viewport;   // +0x22C
	uint32_t unknown244;   // +0x244
	uint32_t unknown248;   // +0x248
	cRZAutoRefCount<IUnkT> thisPtr;   // +0x24C
	bool b250;   // +0x250
	bool b251;   // +0x251
	bool b252;   // +0x252
	bool b253;   // +0x253
	bool b254;   // +0x254
	bool notReady;   // +0x255
	bool initialised;   // +0x256
	bool texturesEnabled;   // +0x257
	uint32_t colorC[4];   // +0x258
	int32_t unknown268;   // +0x268
	bool b26C;   // +0x26C
	bool b26D;   // +0x26D
	char pad_0x26E[0x2];
	std::vector<sRegion> regions;   // +0x270
	bool b27C;   // +0x27C
	bool b27D;   // +0x27D
	char pad_0x27E[0x2];
	D3DMATERIAL7 material;   // +0x280
	cLightVector lights;   // +0x2C4
	bool lightingOn;   // +0x2D0
	bool b2D1;
	bool vertexColorAmbient;   // +0x2D2
	bool vertexColorDiffuse;   // +0x2D3
};
template <class T> inline void DevRelease(cComPtr<T> &m) { T *t_ = m.p; if (t_) { m.p = 0; t_->Release(); } }
#define DEVREL(m) DevRelease(m)
}

#endif
