// cTexMgr::Define of the Direct3D 7 driver's texture manager (nSGLDX7::cTexMgr, see DX7TexMgr.cpp; member
// names inferred). In a source of its own: next to InitDefaults (0x0088B260) cl inlines it there.
#include <vector>
#include <string.h>
#include "cRZRefCount.h"
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

namespace nSGLDX7
{
struct sTexParams_0088A900
{
	sTexParams_0088A900() {}
	sTexParams_0088A900(uint32_t a, uint32_t b, uint32_t c, uint32_t d) : wrapS(a), wrapT(b), minFilter(c), magFilter(d) {}
	uint32_t wrapS, wrapT, minFilter, magFilter;
};

class IUnk7_0088A900
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};

// COM interface pointer with the usual copy semantics (as in the texture entries of the
// device state object)
class cSurfRef_0088A900
{
public:
	cSurfRef_0088A900() : p(0) {}
	cSurfRef_0088A900(const cSurfRef_0088A900 &o) : p(o.p) { if (p) p->AddRef(); }
	~cSurfRef_0088A900() { if (p) p->Release(); }
	cSurfRef_0088A900 &operator=(const cSurfRef_0088A900 &o)
	{
		if (this != &o)
		{
			IUnk7_0088A900 *old = p;
			if (o.p != old)
			{
				if (o.p)
					o.p->AddRef();
				p = o.p;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	cSurfRef_0088A900 &operator=(IUnk7_0088A900 *q)
	{
		IUnk7_0088A900 *old = p;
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
	void Set(IUnk7_0088A900 *q);                      // 0x00886EF0 (the assignment, out of line)
	IUnk7_0088A900 **operator&();                     // 0x008846D0 (releases, then gives the slot)
	IUnk7_0088A900 *p;
};

struct sTexSlot_0088A900
{
	sTexSlot_0088A900() : valid(false), u04(0), u08(0), u0C(0), priority(0.5f), format(4), flags(0), params(0, 0, 3, 3)
	{
	}
	bool valid;              // +0x00
	uint32_t u04, u08, u0C;
	float priority;          // +0x10
	uint32_t format;         // +0x14
	uint32_t flags;          // +0x18
	sTexParams_0088A900 params;       // +0x1C
	cSurfRef_0088A900 surface;   // +0x2C
};

// the pixel format record of the texture formats table (0x28 bytes, fields as the
// DDPIXELFORMAT they are copied into)
struct sPixFmt_0088A900
{
	uint32_t maskA, maskR, maskG, maskB;
	uint32_t flags, fourCC, bitCount;
	uint32_t pad[3];
};

// the part of a DDSURFACEDESC2 the texture creation fills (0x7C bytes)
struct sSurfDesc_0088A900
{
	uint32_t size;          // +0x00
	uint32_t flags;         // +0x04
	uint32_t height;        // +0x08
	uint32_t width;         // +0x0C
	uint32_t pitch;         // +0x10
	uint32_t u14;
	uint32_t mipCount;      // +0x18
	uint32_t u1C[(0x48 - 0x1C) / 4];
	uint32_t pfSize;        // +0x48
	uint32_t pfFlags;       // +0x4C
	uint32_t pfFourCC;      // +0x50
	uint32_t pfBits;        // +0x54
	uint32_t pfMaskR;       // +0x58
	uint32_t pfMaskG;       // +0x5C
	uint32_t pfMaskB;       // +0x60
	uint32_t pfMaskA;       // +0x64
	uint32_t caps;          // +0x68
	uint32_t caps2;         // +0x6C
	uint32_t caps3, caps4, u78;
};

struct sFmtSlot_0088A900 { uint32_t v[8]; };

class IDD7_0088A900
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
	virtual long __stdcall Compact() = 0;
	virtual long __stdcall CreateClipper(uint32_t, void **, void *) = 0;
	virtual long __stdcall CreatePalette(uint32_t, void *, void **, void *) = 0;
	virtual long __stdcall CreateSurface(sSurfDesc_0088A900 *, IUnk7_0088A900 **, void *) = 0;
};

class cTexMgr_0088A900 : public cRZRefCount
{
public:
	cTexMgr_0088A900();                               // 0x0088AF30
	virtual ~cTexMgr_0088A900();                      // deleting destructor 0x0088B070
	bool IsTex(uint32_t texture) { if (texture >= entries.size()) return false; return entries[texture].valid; }
	bool Ok(uint32_t texture) { return texture < entries.size() && entries[texture].valid; }
	bool HasTexture(uint32_t texture);       // 0x0088A490
	bool HasAlpha(uint32_t texture);         // 0x0088A4F0
	sTexSlot_0088A900 *GetEntry(uint32_t texture);   // 0x0088A550
	void SetPriority(uint32_t texture, float p);   // 0x0088A5A0
	bool SetParameter(uint32_t texture, uint32_t which, int value);   // 0x0088A610
	bool GetParams(uint32_t texture, sTexParams_0088A900 *out);   // 0x0088A6B0
	void Delete(uint32_t texture);           // 0x0088ADF0
	void ReleaseAll();                       // 0x0088A400
	uint32_t Create();                       // 0x0088B160
	bool CreateSurf(const sPixFmt_0088A900 *pf, uint32_t flags, uint32_t width, uint32_t height, uint32_t mips, IUnk7_0088A900 **out);   // 0x0088A720
	bool Define(uint32_t tex, uint32_t flags, uint32_t fmt, uint32_t height, uint32_t width, uint32_t mips);   // 0x0088A900
	void SetDevice(IUnk7_0088A900 *dev);              // 0x0088AC40
	bool Upload(uint32_t tex, uint32_t level, uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t fmt, uint32_t a, uint32_t b, const void *data);   // 0x0088ACD0
	void Shutdown();                         // 0x0088B0D0
	void InitDefaults();                     // 0x0088B260
	void Init(IUnk7_0088A900 *ddIn, IUnk7_0088A900 *devIn, const void *caps);   // 0x0088B2C0
private:
	cSurfRef_0088A900 dd;        // +0x08
	cSurfRef_0088A900 device;    // +0x0C
	sPixFmt_0088A900 formats[8];      // +0x10
	sFmtSlot_0088A900 slots[15];      // +0x150
	std::vector<sTexSlot_0088A900> entries;   // +0x330
	std::vector<uint32_t> freeList;   // +0x33C
};

// (re)defines a texture: its size, format and flags; the surface is only created when there is a device
#pragma code_seg(".text$0088A900")
bool cTexMgr_0088A900::Define(uint32_t tex, uint32_t flags, uint32_t fmt, uint32_t height, uint32_t width, uint32_t mips)
{
	if (!IsTex(tex))
		return false;
	sTexSlot_0088A900 *e = &entries[tex];
	if (1 > width || height < 1 || width > 0x1000 || height > 0x1000)
		return false;
	e->u08 = width;
	e->u0C = mips;
	e->flags = flags;
	e->u04 = height;
	const sPixFmt_0088A900 *src = &formats[fmt];
	e->format = fmt;
	sPixFmt_0088A900 pf = *src;
	if (device.p)
		return CreateSurf(&pf, flags, height, width, mips, &e->surface);
	e->surface = 0;
	return true;
}

#pragma code_seg()
}  // namespace nSGLDX7
