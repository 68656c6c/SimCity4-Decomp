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
#include "IDirect3DDevice7.h"
#include "sStage.h"
#include "IDirectDraw7.h"
#include "DX7Driver.h"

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

template <class T> class cComPtr_008853B0
{
public:
	cComPtr_008853B0() : p(0) {}
	~cComPtr_008853B0() { if (p) p->Release(); }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	cComPtr_008853B0 &operator=(T *q) { p = q; return *this; }
	T *p;
};

uint32_t MapHRSlow_008853B0(long hr);   // 0x00881A90

// a Direct3D 7 light (D3DLIGHT7, 0x68 bytes); the default is what the

typedef const void *voidcp_008853B0;

#pragma code_seg(".text$008853B0")
bool cGDriver::ReadBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcX, int32_t srcY)
{
	if (notReady)
		return false;
	int32_t index = region - 1;
	if (x < 0)
		return false;
	if (y < 0)
		return false;
	int32_t right = x + width;
	if ((uint32_t)right > viewport.width)
		return false;
	int32_t bottom = y + height;
	if ((uint32_t)bottom > viewport.height)
		return false;
	long hr = devState->Prepare();
	if (hr)
		lastError = MapHRSlow_008853B0(hr);
	sRegion *r = &regions[index];
	if (!r->surface)
		return false;
	IDDSurface7 *src;
	if (r->type == 0)
		src = surfA;
	else if (r->type == 1)
		src = surfB;
	else if (r->type == 2)
		src = surfC;
	else
		return false;
	if (!src)
		return false;
	sRect4i rectA = { srcX, srcY, width + srcX, height + srcY };
	sRect4i rectB = { x, y, right, bottom };
	bool ok = true;
	while (true)
	{
		hr = r->surface->Blt(&rectB, src, &rectA, 0x1000200, NULL);
		if (hr < 0)
			hr = r->surface->Blt(&rectB, src, &rectA, 0x1000000, NULL);
		if (hr >= 0)
			return ok;
		if (hr != (long)0x887601C2)
			return false;
		bool intact = r->surface->IsLost() == 0;
		if (thisPtr->Method11() < 0)
			return false;
		devState->RecreateAll();
		if (intact && (x > 0 || y > 0 || width != r->width || height != r->height))
		{
			uint32_t fx[25] = { 0x64 };   // DDBLTFX
			fx[20] = 0;
			if (r->type == 0)
				r->surface->Blt(NULL, NULL, NULL, 0x1000400, fx);
			else if (r->type == 1)
				r->surface->Blt(NULL, NULL, NULL, 0x3000000, fx);
			ok = false;
		}
	}
}

}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
