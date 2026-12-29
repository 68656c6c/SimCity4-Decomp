// A GDI/DrawDib back-buffer window helper (vtable 0x00ACC9D0 neighbours; names inferred).
#include <vector>
#include <string.h>
#include "cRZRefCount.h"

template<int N> struct Idx_008F3A90 {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008F3A90<N>) = 0; };
template<> struct Fill<0> {};

extern "C"
{
	__declspec(dllimport) void *__stdcall GetDC_008F3A90(void *hwnd);
	__declspec(dllimport) int __stdcall ReleaseDC_008F3A90(void *hwnd, void *hdc);
}

struct sSurf_008F3A90
{
	char *bits;
	int pitch, w, h, bpp;
	uint32_t rmask, gmask, bmask, amask;
};

struct sMode_008F3A90 { uint32_t index; uint32_t w, h, bpp, d4, d5, d6, d7; bool full, x21, ok, x23; uint32_t d9, d10, d11, d12; };   // 0x34 bytes

class cBackBufIf_008F3A90
{
public:
	virtual bool QueryInterface(uint32_t iid, void **ppv) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;
	virtual void Shutdown() = 0;
	virtual void Reset() = 0;
	virtual bool EnumModes_008F3A90() = 0;
	virtual int GetModeCount_008F3A90() = 0;
	virtual void GetMode_008F3A90(int idx, sMode_008F3A90 *out) = 0;
	virtual int v9_008F3A90() = 0;
	virtual int Open(void *hwnd, int w, int h, int unused, bool fullscreen) = 0;
	virtual void Close() = 0;
	virtual int IsOpen() = 0;
	virtual bool v13_008F3A90() = 0;
	virtual int v14_008F3A90() = 0;
	virtual bool Lock(sSurf_008F3A90 *out) = 0;
	virtual void v16_008F3A90() = 0;
	virtual int v17_008F3A90() = 0;
	virtual void v18_008F3A90(int a) = 0;
	virtual bool Realize_008F3A90(bool a) = 0;
	virtual bool v20_008F3A90() = 0;
	virtual bool Draw_008F3A90(int x, int y, int cw, int ch) = 0;
	virtual bool DrawAll_008F3A90() = 0;
};

struct IClip_008F3A90
{
	virtual void g0_008F3A90();
	virtual void g1_008F3A90();
	virtual unsigned long __stdcall Release();
	virtual void g3_008F3A90();
	virtual void g4_008F3A90();
	virtual void g5_008F3A90();
	virtual void g6_008F3A90();
	virtual void g7_008F3A90();
	virtual long __stdcall SetHWnd(unsigned long,void*);
};
struct ISurf_008F3A90
{
	virtual long __stdcall QueryInterface(const void*,void**);
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
	virtual void g3_008F3A90();
	virtual void g4_008F3A90();
	virtual long __stdcall Blt_008F3A90(void*,ISurf_008F3A90*,void*,unsigned long,void*);
	virtual void g6_008F3A90();
	virtual void g7_008F3A90();
	virtual void g8_008F3A90();
	virtual void g9_008F3A90();
	virtual void g10_008F3A90();
	virtual long __stdcall Flip_008F3A90(void*,unsigned long);
	virtual long __stdcall GetAttachedSurface_008F3A90(uint32_t*,void**);
	virtual void g13_008F3A90();
	virtual void g14_008F3A90();
	virtual void g15_008F3A90();
	virtual void g16_008F3A90();
	virtual long __stdcall GetDC_008F3A90(void**);
	virtual void g18_008F3A90();
	virtual void g19_008F3A90();
	virtual void g20_008F3A90();
	virtual long __stdcall GetPixelFormat(void*);
	virtual void g22_008F3A90();
	virtual void g23_008F3A90();
	virtual long __stdcall IsLost_008F3A90();
	virtual long __stdcall Lock(void*,void*,unsigned long,void*);
	virtual long __stdcall ReleaseDC_008F3A90(void*);
	virtual long __stdcall Restore();
	virtual long __stdcall SetClipper(IClip_008F3A90*);
	virtual void g29_008F3A90();
	virtual void g30_008F3A90();
	virtual void g31_008F3A90();
	virtual long __stdcall Unlock(void*);
};
struct IDD_008F3A90
{
	virtual long __stdcall QueryInterface(const void*,void**);
	virtual void g1_008F3A90();
	virtual unsigned long __stdcall Release();
	virtual void g3_008F3A90();
	virtual void g4_008F3A90();
	virtual long __stdcall CreateClipper_008F3A90(unsigned long,IClip_008F3A90**,void*);
	virtual long __stdcall CreateSurface(void*,ISurf_008F3A90**,void*);
	virtual void g7_008F3A90();
	virtual long __stdcall EnumDisplayModes_008F3A90(unsigned long, void*, void*, void*);
	virtual void g9_008F3A90();
	virtual void g10_008F3A90();
	virtual long __stdcall GetCaps(void*,void*);
	virtual void g12_008F3A90();
	virtual void g13_008F3A90();
	virtual void g14_008F3A90();
	virtual void g15_008F3A90();
	virtual void g16_008F3A90();
	virtual void g17_008F3A90();
	virtual void g18_008F3A90();
	virtual long __stdcall RestoreDisplayMode_008F3A90();
	virtual long __stdcall SetCooperativeLevel(void*,unsigned long);
	virtual long __stdcall SetDisplayMode(unsigned long,unsigned long,unsigned long,unsigned long,unsigned long);
};
struct sDDCaps_008F3A90 { uint32_t dwSize, dwCaps; char pad[0x17c - 8]; };
struct sDDPF_008F3A90 { uint32_t size, flags, fourcc, bpp, r, g, b, a; };

class cDDraw_008F3A90 : public cBackBufIf_008F3A90, public cRZRefCount
{
public:
	cDDraw_008F3A90();
	~cDDraw_008F3A90();
	virtual bool QueryInterface(uint32_t iid, void **ppv);
	virtual uint32_t AddRef() { return cRZRefCount::AddRef(); }
	virtual uint32_t Release() { return cRZRefCount::Release(); }
	virtual bool Init();
	virtual void Shutdown();
	virtual void Reset() { b33 = false; }
	virtual bool EnumModes_008F3A90();
	virtual int GetModeCount_008F3A90();
	virtual void GetMode_008F3A90(int idx, sMode_008F3A90 *out);
	virtual int v9_008F3A90() { return (int)dd; }
	virtual int Open(void *hwndA, int wA, int hA, int unused, bool fullscreen);
	virtual void Close();
	virtual int IsOpen() { return primary != 0; }
	virtual bool v13_008F3A90() { return flip; }
	virtual int v14_008F3A90() { return nBuf; }
	virtual bool Lock(sSurf_008F3A90 *out);
	virtual void v16_008F3A90();
	virtual int v17_008F3A90();
	virtual void v18_008F3A90(int a);
	virtual bool Realize_008F3A90(bool a) { return false; }
	virtual bool v20_008F3A90();
	virtual bool Draw_008F3A90(int x, int y, int cw, int ch);
	virtual bool DrawAll_008F3A90() { return Draw_008F3A90(0, 0, w, h); }
	bool CreateSurfaces_008F3A90(int n);
	bool CreateBack_008F3A90();
	bool EnumModes2_008F3A90();
	void* hmod;
	void* pDDCreate;
	void* pClipCreate;
	void* hwnd;
	IDD_008F3A90* dd;
	IClip_008F3A90* clipper;
	ISurf_008F3A90* primary;
	ISurf_008F3A90* back;
	ISurf_008F3A90* cur;
	bool modeSet;
	bool b31;
	bool flip;
	bool b33;
	int nBuf;
	sDDPF_008F3A90 pf;
	int w;
	int h;
	uint32_t lockFlags;
	std::vector<sMode_008F3A90> modes;
	uint32_t maxW, maxH;
};




#pragma code_seg(".text$008F3A90")
int cDDraw_008F3A90::Open(void *window, int width, int height, int bitsPerPixel, bool fullscreen)
{
	Close();
	w = width;
	h = height;
	bool canFlip = false;
	sDDCaps_008F3A90 caps = { sizeof(sDDCaps_008F3A90) };
	lockFlags = 0x801;
	hwnd = window;
	if (dd->GetCaps(&caps, 0) >= 0 && !(caps.dwCaps & 0x2000000))
		canFlip = true;
	if (!fullscreen)
	{
		if (dd->SetCooperativeLevel(0, 8) < 0)
		{
			Close();
			return 1;
		}
		if (((long(__stdcall *)(unsigned long, IClip_008F3A90 **, void *))pClipCreate)(0, &clipper, 0) < 0)
		{
			Close();
			return 2;
		}
		clipper->SetHWnd(0, window);
		if (!CreateSurfaces_008F3A90(1))
		{
			Close();
			return 2;
		}
		primary->SetClipper(clipper);
		if (!CreateBack_008F3A90())
		{
			Close();
			return 2;
		}
		b31 = true;
	}
	else
	{
		if (dd->SetCooperativeLevel(window, 0x11) < 0)
		{
			Close();
			return 1;
		}
		if (dd->SetDisplayMode(w, h, bitsPerPixel, 0, 0) < 0)
		{
			Close();
			return 2;
		}
		modeSet = true;
		if (canFlip && b33)
		{
			if (!CreateSurfaces_008F3A90(3))
			{
				Close();
				return 2;
			}
			b31 = false;
		}
		else
		{
			if (!CreateSurfaces_008F3A90(1) || !CreateBack_008F3A90())
			{
				Close();
				return 2;
			}
			b31 = true;
		}
	}
	memset(&pf, 0, sizeof(pf));
	pf.size = 0x20;
	if (primary->GetPixelFormat(&pf) < 0)
	{
		Close();
		return 2;
	}
	if (pf.flags & 0x1838)
	{
		Close();
		return 2;
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
