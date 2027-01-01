// nSGLDX7::cGDriver, part 3: small methods on the cIGZGDriver view (see
// w18_dxa.cpp for the naming and the stand-in view struct).
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

#define B(o) (*(u8 *)((char *)this + (o)))
#define W(o) (*(u32 *)((char *)this + (o)))

u32 __cdecl PackColor8DA4A0(float r, float g, float b, float a);   // 0x008DA4A0

namespace nRZSimGL { u32 PackStandardVertexFormat(i32 format); }   // 0x008D01F0
namespace nRZSimGL { u32 StandardVFStride(i32 format); }   // 0x008D0370

#include "cDX7Obj.h"

struct cDX7TexMgr   // texture manager at +0x354 of the driver
{
	bool Fn8DEBA0(u32 count, const u32 *textures, u32 stageTex);   // 0x008DEBA0
	void Fn8DE930();                                               // 0x008DE930
};

struct sDX7Mode   // one entry of the video mode list (52 bytes; the sGDMode of the interface)
{
	u32 f[13];
};

#include "cDX7View.h"

#pragma code_seg(".text$008DB780")
void cDX7View::ColorMultiplier(float r, float g, float b)
{
	W(0x1c4) = (W(0x1c4) & 0xff000000) | PackColor8DA4A0(r, g, b, 0.0f);
}

#pragma code_seg(".text$008DB7C0")
void cDX7View::AlphaMultiplier(float a)
{
	W(0x1c4) = (W(0x1c4) & 0x00ffffff) | PackColor8DA4A0(0.0f, 0.0f, 0.0f, a);
}

#pragma code_seg(".text$008DC6C0")
u32 cDX7View::CountVideoModes()
{
	return (i32)((sDX7Mode *)W(0x3a0) - (sDX7Mode *)W(0x39c));
}

#pragma code_seg(".text$008DC320")
void cDX7View::GetVideoModeInfoCurrent(sDX7Mode &mode)
{
	mode = *(sDX7Mode *)((char *)this + 0x3a8);
}

#pragma code_seg(".text$008DC340")
void cDX7View::SetViewportFull()
{
	v74(0, 0, W(0x194), W(0x198));
}

extern const char *gDriverInfo;   // 0x00B5C444

#pragma code_seg(".text$008DC730")
const char *cDX7View::GetDriverInfo()
{
	return gDriverInfo;
}

#pragma code_seg(".text$008DC400")
u32 cDX7View::Punt(u32 code, u8 *data)
{
	if (code == 0x6C4236E7)
	{
		B(0x1d1) = *data;
		return 0;
	}
	if (code == 0x8A8CAFB7)
		return W(0x90) & 7;
	return 0;
}

#pragma code_seg(".text$008DA980")
u32 cDX7View::MakeVertexFormat(u32 format)
{
	return nRZSimGL::PackStandardVertexFormat(format);
}

#pragma code_seg(".text$008DA990")
u32 cDX7View::VertexFormatStride(u32 format)
{
	return nRZSimGL::StandardVFStride(format);
}

#pragma code_seg(".text$008DC360")
void cDX7View::SetViewport(u32 x, u32 y, u32 w, u32 h)
{
	if (x > W(0x194))
		x = W(0x194);
	if (y > W(0x198))
		y = W(0x198);
	if (x + w > W(0x194))
		w = W(0x194) - x;
	if (y + h > W(0x198))
		h = W(0x198) - y;
	W(0xb4) = x;
	W(0xc0) = h;
	W(0xb8) = W(0x198) - y - h;
	W(0xbc) = w;
	cDX7Obj *obj = (cDX7Obj *)((char *)this - 8);
	obj->Fn8DB8D0();
	obj->Fn8DC160(W(0xb4), W(0xb8), W(0xbc) + W(0xb4), W(0xc0) + W(0xb8));
}

#pragma code_seg(".text$008DBAD0")
void cDX7View::Flush()
{
	cDX7Obj *obj = (cDX7Obj *)((char *)this - 8);
	obj->Fn8E0100();
	obj->Fn8E1F00();
	((cDX7TexMgr *)((char *)this + 0x354))->Fn8DE930();
}

#pragma code_seg(".text$008DB820")
void cDX7View::DeleteTextures(u32 count, const u32 *textures)
{
	((cDX7Obj *)((char *)this - 8))->Fn8E0100();
	if (((cDX7TexMgr *)((char *)this + 0x354))->Fn8DEBA0(count, textures, W(0x238)))
		v58(0, 0);
}

#pragma code_seg(".text$008DBA30")
void cDX7View::LoadIdentity()
{
	for (i32 i = 0; i < 16; i++)
		(*(float **)((char *)this + 0x18c))[i] = 0.0f;
	(*(float **)((char *)this + 0x18c))[0] = 1.0f;
	(*(float **)((char *)this + 0x18c))[5] = 1.0f;
	(*(float **)((char *)this + 0x18c))[10] = 1.0f;
	(*(float **)((char *)this + 0x18c))[15] = 1.0f;
	((cDX7Obj *)((char *)this - 8))->Fn8DB8D0();
}

#define STAGEFLAG (*((u8 *)this + W(0x230) * 32 + 0x254))

#pragma code_seg(".text$008DBB00")
void cDX7View::Enable(u32 state)
{
	switch (state)
	{
	case 5:
		STAGEFLAG |= 1;
		if (W(0x230) == 0)
		{
			W(0x90) |= 0x4000;
			B(0x1ce) = 1;
			return;
		}
		break;
	case 4:
		B(0x1cb) = 1;
		break;
	case 0:
		B(0x1cc) = 1;
		break;
	case 1:
		B(0x1c8) = 1;
		break;
	case 3:
		B(0x1ca) = 1;
		break;
	case 7:
		((cDX7Obj *)((char *)this - 8))->Fn8E0100();
		B(0x1d0) = 1;
		break;
	}
	B(0x1ce) = 1;
}

#pragma code_seg(".text$008DBBE0")
void cDX7View::Disable(u32 state)
{
	switch (state)
	{
	case 5:
		STAGEFLAG &= 0xfe;
		if (W(0x230) == 0)
		{
			W(0x90) &= 0xffffbfff;
			B(0x1ce) = 1;
			return;
		}
		break;
	case 4:
		B(0x1cb) = 0;
		break;
	case 0:
		B(0x1cc) = 0;
		break;
	case 1:
		B(0x1c8) = 0;
		break;
	case 3:
		B(0x1ca) = 0;
		break;
	case 7:
		((cDX7Obj *)((char *)this - 8))->Fn8E0100();
		B(0x1d0) = 0;
		break;
	}
	B(0x1ce) = 1;
}

#pragma code_seg(".text$008DBCC0")
u8 cDX7View::IsEnabled(u32 state)
{
	switch (state)
	{
	case 0: return B(0x1cc);
	case 1: return B(0x1c8);
	case 3: return B(0x1ca);
	case 4: return B(0x1cb);
	case 5: return STAGEFLAG & 1;
	case 7: return B(0x1d0);
	}
	return 0;
}

#pragma code_seg()
