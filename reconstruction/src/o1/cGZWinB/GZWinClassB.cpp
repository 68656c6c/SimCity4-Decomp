// flags: o1
// A window that draws its outline; class and members in cGZWinOutline.h.
#include "gzcom.h"
#include "cGZWinOutline.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"

#pragma code_seg(".text$009CB247")
bool cGZWinOutline::QueryInterface(uint32_t iid, void **outPtr)
{
	bool found = (iid == 0xE303E5AE);
	if (found)
	{
		*outPtr = static_cast<cIGZWinOutline *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009D6090")
uint32_t cGZWinOutline::AddRef()
{
	return cGZWin::AddRef();
}

#pragma code_seg(".text$009D6098")
uint32_t cGZWinOutline::Release()
{
	return cGZWin::Release();
}

#pragma code_seg(".text$009CBD01")
void cGZWinOutline::SetFlags(uint32_t newFlags)
{
	outlineFlags = newFlags;
}

#pragma code_seg(".text$009CB390")
void cGZWinOutline::SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
	switch (index)
	{
	case 0:
		cGZWin::SetFillColor(red, green, blue);
		break;
	case 1:
		darkOutlineColor = (((0xFFFFFF00 | red) << 8 | green) << 8) | blue;
		break;
	case 2:
		lightOutlineColor = (((0xFFFFFF00 | red) << 8 | green) << 8) | blue;
		break;
	}
}

#pragma code_seg(".text$009CB3FC")
void cGZWinOutline::GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue)
{
	uint8_t *c;
	switch (index)
	{
	case 0:
		cGZWin::GetFillColor(red, green, blue);
		return;
	case 1:
		c = (uint8_t *)&darkOutlineColor;
		break;
	case 2:
		c = (uint8_t *)&lightOutlineColor;
		break;
	default:
		return;
	}
	red = c[2];
	green = c[1];
	blue = c[0];
}

#pragma code_seg(".text$009CB449")
uint32_t cGZWinOutline::GetFillColorNative()
{
	return cGZWin::GetFillColor();
}

#pragma code_seg(".text$009CB451")
void cGZWinOutline::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
}

#pragma code_seg(".text$009CB459")
void cGZWinOutline::SetDarkOutlineColor(uint32_t color)
{
	uint8_t red, green, blue;
	RZGetGraphicSystem()->ConvertNativeValueToRGB(color, red, green, blue);
	SetColor(1, red, green, blue);
}

#pragma code_seg(".text$009CB497")
void cGZWinOutline::SetLightOutlineColor(uint32_t color)
{
	uint8_t red, green, blue;
	RZGetGraphicSystem()->ConvertNativeValueToRGB(color, red, green, blue);
	SetColor(2, red, green, blue);
}

#pragma code_seg(".text$009CB4D5")
uint32_t cGZWinOutline::GetDarkOutlineColor()
{
	cIGZGraphicSystem *g = RZGetGraphicSystem();
	uint8_t *c = (uint8_t *)&darkOutlineColor;
	return g->ConvertRGBValueToNative(c[2], c[1], c[0]);
}

#pragma code_seg(".text$009CB500")
uint32_t cGZWinOutline::GetLightOutlineColor()
{
	cIGZGraphicSystem *g = RZGetGraphicSystem();
	uint8_t *c = (uint8_t *)&lightOutlineColor;
	return g->ConvertRGBValueToNative(c[2], c[1], c[0]);
}

#pragma code_seg(".text$009CB269")
void cGZWinOutline::ResizeToFitVertexBounds(bool shrink)
{
	int32_t w = vertexBounds.right;
	if (!shrink && w < GetW())
		w = GetW();
	if (w < 0)
		w = 0;
	int32_t h = vertexBounds.bottom;
	if (!shrink && h < GetH())
		h = GetH();
	if (h < 0)
		h = 0;
	SetSize(w, h);
}

#pragma code_seg(".text$009CB2EE")
void cGZWinOutline::GetVertexBounds(cRZRect &out) const
{
	out = vertexBounds;
}

#pragma code_seg(".text$009CB303")
int32_t cGZWinOutline::GetPolyCount() const
{
	if (outlineFlags & 0x10)
		return pointCount;
	return 4;
}

#pragma code_seg(".text$009CB317")
bool cGZWinOutline::GetShapePoly(cRZPoint *out)
{
	if (outlineFlags & 0x10)
	{
		for (int32_t i = 0; i < pointCount; i++)
			out[i] = points[i];
	}
	else
	{
		out[0].x = rect24.left;
		out[0].y = rect24.top;
		out[1].x = rect24.left;
		out[1].y = rect24.bottom;
		out[2].x = rect24.right;
		out[2].y = rect24.bottom;
		out[3].x = rect24.right;
		out[3].y = rect24.top;
	}
	return true;
}

#pragma code_seg(".text$009CBE10")
void cGZWinOutline::ClearScanlines()
{
	scanlines.clear();
	scanlinesBuilt = false;
}

#pragma code_seg(".text$009CC1F8")
void cGZWinOutline::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	ClearScanlines();
	BuildScanlines();
}

#pragma code_seg(".text$009CBBFF")
cGZWinOutline::cGZWinOutline()
	: outlineFlags(1), darkOutlineColor(0), lightOutlineColor(0xFFFFFFFF), pointCount(0), points(0), scanlinesBuilt(false), vertexBounds(0, 0, 0, 0)
{
	uint8_t r, g, b;
	RZGetWinCtrlMgr()->DefaultColor(0xA8963FAD, r, g, b);
	SetColor(1, r, g, b);
	RZGetWinCtrlMgr()->DefaultColor(0x08963FAF, r, g, b);
	SetColor(2, r, g, b);
	RZGetWinCtrlMgr()->DefaultColor(0x68963F6F, r, g, b);
	SetColor(0, r, g, b);
}

#pragma code_seg(".text$009CBE2C")
cGZWinOutline::~cGZWinOutline()
{
	delete points;
	ClearScanlines();
}
#pragma code_seg()
