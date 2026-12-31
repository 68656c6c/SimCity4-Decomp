// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <float.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cGZWinPie.h"
#include "cIGZPieCanvas.h"
#include "cPieShape.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

#pragma warning(disable: 4716)

// ---- cGZWinPie (provisional name): the family of windows behind the vtables
// 0xADE188 / 0xADE648 / 0xADEA90 / 0xADEEC0 / 0xADF2E8. cGZWin first, with the
// interface cIGZWinPie (iid 0x02CF2351) at +0xD8. The interface methods are numbered
// by vtable slot; members are named by their offset from the interface.

class cHtmlCell;
extern const float gFloatMin;   // 0x00A81054
extern const float gFloatUnset;   // 0x00B17C1C

// ---- shape objects the pie windows draw (names inferred): a base with a
// virtual destructor and a Draw slot, and four derived kinds.
class cIGZPieImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual const cRZRect *GetRect() = 0;   // 12
};

class cPieShapeObj : public cPieShape
{
public:
	cPieShapeObj();
	virtual ~cPieShapeObj();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	virtual bool Slot2() { return true; }
	virtual void SetObject(cIGZPieImage *img);
	cIGZPieImage *obj;
	int32_t x, y;
	bool flag;
};

class cPieShapeLine : public cPieShape
{
public:
	cPieShapeLine() : obj(0), v1c(1) {}
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	cIGZUnknown *obj;
	int32_t v1c;
};

class cPieShapeFill : public cPieShape
{
public:
	cPieShapeFill();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	bool b18;
	int32_t i1c;
	int32_t i20;
	bool b24;
	int32_t i28;
};

class cPieShapeRadial : public cPieShape
{
public:
	cPieShapeRadial();
	virtual void Draw(cIGZWinPie *target, cIGZPieCanvas *c);
	cRZRect rect;
	cIGZUnknown *obj;
	int32_t i1c;
	bool b20, b21;
	int32_t i24;
	float f28;
};

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl tan(double);

extern void __cdecl FUN_00931180(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f);

#pragma code_seg(".text$009B20B2")
void cGZWinPie::Slot25(int32_t i, uint32_t n, bool flag)
{
	float r = (f8C[i] - f84[i]) / (float)n;
	if (flag)
	{
		int32_t c = V162(i, r);
		if (c <= 4)
			c = 4;
		r = V163(i, c);
	}
	f94[i] = r;
}

#pragma code_seg(".text$009B21E5")
void cGZWinPie::Slot34(int32_t i, uint32_t n, bool flag)
{
	float r = f94[i] / (float)n;
	float *p = &f9C[i];
	V162(i, *p);
	if (flag)
	{
		if (V162(i, r) < 2)
		{
			r = V163(i, 2);
			if (r > f94[i] * 0.5f)
				flags77[i] = 0;
		}
	}
	*p = r;
}

#pragma code_seg(".text$009B2365")
void cGZWinPie::V166(int32_t i)
{
	int32_t r;
	if (f84[i] == gFloatMin)
		r = i == 0 ? rect08.left : rect08.bottom;
	else
	{
		float *p = &f8C[i];
		if (*p == gFloatMin)
			r = i == 0 ? rect08.right : rect08.top;
		else
		{
			r = V162(i, *p);
			if (i == 0)
				r = rect08.right - r;
			else
				r += rect08.top;
		}
	}
	iC4[i] = r;
}

#pragma code_seg(".text$009B2431")
void cGZWinPie::Refresh(cIGZPieCanvas *c)
{
	if (!c)
	{
		c = (cIGZPieCanvas *)member68;
		if (!c)
			return;
	}
	if (!byte18)
		V151();
	V170();
	for (int32_t i = 0; i < 2; i++)
		V166(i);
	V152(c);
	V153(c);
	V154(c);
	V155(c, 7);
	V156(c, 7);
	V157(c);
	V158(c);
	V159(c);
}

#pragma code_seg(".text$009B24E1")
void cGZWinPie::V154(cIGZPieCanvas *c)
{
	if (b74)
	{
		if (c->Lock(0x8004))
		{
			Slot43(c, rect08.left, rect08.top, rect08.left, rect08.bottom, obj80, 1);
			Slot43(c, rect08.left, rect08.bottom, rect08.right, rect08.bottom, obj80, 1);
			c->Unlock(0x8004);
		}
	}
}

#pragma code_seg(".text$009B25CC")
bool cGZWinPie::Slot41(uint32_t n)
{
	if (n > cap14C)
		delete[] (char *)buf148;
	cap14C = n;
	buf148 = new char[n];
	return true;
}

#pragma code_seg(".text$009B2602")
bool cGZWinPie::Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f)
{
	bool locked = false;
	if (!c->IsLocked())
	{
		if (!c->Lock(0x8004))
			return false;
		locked = true;
	}
	bool r = c->Slot28(a, b, d, e, o, f);
	if (locked)
		c->Unlock(0x8004);
	return r;
}

#pragma code_seg(".text$009B265D")
void cGZWinPie::Slot44(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f)
{
	FUN_00931180(c, r, v, f);
}

#pragma code_seg(".text$009B2678")
bool cGZWinPie::Slot46(cIGZUnknown *a, cIGZPieCanvas *c, const cRZRect *b, const cRZRect *d)
{
	bool locked = false;
	if (!c->IsLocked())
	{
		if (!c->Lock(0x8010))
			return false;
		locked = true;
	}
	bool r = c->Slot29(a, b, d, 0);
	if (locked)
		c->Unlock(0x8010);
	return r;
}

#pragma code_seg(".text$009B35D3")
int32_t cGZWinPie::V169(int32_t i)
{
	int32_t r = 0;
	if (flags75[i])
		r = std::max(r, iA8[i]);
	if (flags77[i])
		r = std::max(r, iB0[i]);
	return r;
}

#pragma code_seg(".text$009B38A5")
void cGZWinPie::V152(cIGZPieCanvas *c)
{
	cRZRect rc = rect24;
	int32_t dy = -rc.top;
	int32_t dx = -rc.left;
	rc.top += dy;
	rc.bottom += dy;
	rc.left += dx;
	rc.right += dx;
	if (obj6C)
	{
		cRZRect rc2 = rc;
		if (c->Lock(0x8010))
		{
			Slot46(obj6C, c, &rc2, &rc);
			c->Unlock(0x8010);
		}
	}
	else
	{
		if (b54)
		{
			if (c->Lock(0x8001))
			{
				c->Slot18(int50, &rc);
				c->Unlock(0x8001);
			}
		}
		if (b55)
		{
			if (c->Lock(0x8008))
			{
				Slot44(c, &rc, int58, 1);
				c->Unlock(0x8008);
			}
		}
	}
}

#pragma code_seg(".text$009B3994")
void cGZWinPie::V153(cIGZPieCanvas *c)
{
	if (obj70)
	{
		cRZRect rc = rect08;
		int32_t dy = -rc.top;
		int32_t dx = -rc.left;
		rc.top += dy;
		rc.bottom += dy;
		rc.left += dx;
		rc.right += dx;
		if (c->Lock(0x8010))
		{
			Slot46(obj70, c, &rc, &rect08);
			c->Unlock(0x8010);
		}
	}
	else
	{
		if (b5C)
		{
			if (c->Lock(0x8001))
			{
				c->Slot18(int60, &rect08);
				c->Unlock(0x8001);
			}
		}
		if (b64)
		{
			if (c->Lock(0x8008))
			{
				Slot44(c, &rect08, int68, 1);
				c->Unlock(0x8008);
			}
		}
	}
}

#pragma code_seg(".text$009B3D71")
int32_t cGZWinPie::V160(int32_t axis, float v, int32_t flag)
{
	int32_t r;
	int32_t hi;
	if (axis == 0)
	{
		r = (int32_t)(v / ((f8C[0] - f84[0]) / rect08.Width())) + iC4[0];
		if (!*(char *)&flag)
			goto done;
		if (r < rect08.left)
			r = rect08.left;
		hi = rect08.right;
	}
	else if (axis == 1)
	{
		r = iC4[1] - (int32_t)(v / ((f8C[1] - f84[1]) / rect08.Height()));
		if (!*(char *)&flag)
			goto done;
		if (r < rect08.top)
			r = rect08.top;
		hi = rect08.bottom;
	}
	else
	{
		r = flag;
		goto done;
	}
	if (r > hi)
		r = hi;
done:
	return r;
}

#pragma code_seg(".text$009B3E23")
float cGZWinPie::V161(int32_t axis, int32_t v, int32_t flag)
{
	float r;
	if (axis == 0)
	{
		r = (f8C[0] - f84[0]) / rect08.Width() * (v - iC4[0]);
		if (*(char *)&flag)
		{
			if (r < f84[0])
				r = f84[0];
			if (r > f8C[0])
				r = f8C[0];
		}
	}
	else if (axis == 1)
	{
		r = (f8C[1] - f84[1]) / (rect08.bottom - rect08.top) * (iC4[1] - v);
		if (*(char *)&flag)
		{
			if (r < f84[1])
				r = f84[1];
			if (r > f8C[1])
				r = f8C[1];
		}
	}
	else
		r = *(float *)&flag;
	return r;
}

#pragma code_seg(".text$009B3EFB")
int32_t cGZWinPie::V162(int32_t axis, float v)
{
	float s;
	if (axis == 0)
		s = (f8C[0] - f84[0]) / rect08.Width();
	else if (axis == 1)
		s = (f8C[1] - f84[1]) / (rect08.bottom - rect08.top);
	else
		s = *(float *)&axis;
	return (int32_t)(v / s);
}

#pragma code_seg(".text$009B3F5C")
float cGZWinPie::V163(int32_t axis, int32_t v)
{
	float s;
	if (axis == 0)
		s = (f8C[0] - f84[0]) / rect08.Width();
	else if (axis == 1)
		s = (f8C[1] - f84[1]) / (rect08.bottom - rect08.top);
	else
		s = *(float *)&axis;
	return s * v;
}

#pragma code_seg(".text$009B5990")
bool cGZWinPie::Shutdown()
{
	if (!shapes.empty())
	{
		for (std::list<cHtmlCell *>::iterator it = shapes.begin(); it != shapes.end(); ++it)
		{
			if (*it)
				delete (cPieShape *)*it;
		}
		shapes.clear();
	}
	if (obj40)
	{
		obj40->Release();
		obj40 = 0;
	}
	if (obj6C)
	{
		obj6C->Release();
		obj6C = 0;
	}
	if (obj70)
	{
		obj70->Release();
		obj70 = 0;
	}
	for (int32_t i = 0; i < 2; i++)
	{
		if (obj11C[i])
		{
			obj11C[i]->Release();
			obj11C[i] = 0;
		}
		if (obj12C[i])
		{
			obj12C[i]->Release();
			obj12C[i] = 0;
		}
	}
	if (buf148)
	{
		delete[] (char *)buf148;
		buf148 = 0;
	}
	byte18 = 0;
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009B5A50")
cPieShape *cGZWinPie::Slot50()
{
	cPieShape *p = new cPieShapeLine;
	Slot47(p);
	return p;
}

#pragma code_seg(".text$009B5A84")
cPieShape *cGZWinPie::Slot51()
{
	cPieShape *p = new cPieShapeFill;
	Slot47(p);
	return p;
}

#pragma code_seg(".text$009B5AB1")
cPieShape *cGZWinPie::Slot52()
{
	cPieShape *p = new cPieShapeRadial;
	Slot47(p);
	return p;
}

#pragma code_seg(".text$009B361A")
cPieShape *cGZWinPie::Slot53()
{
	cPieShape *p = new cPieShapeObj;
	Slot47(p);
	return p;
}

#pragma code_seg(".text$009B5ADE")
void cGZWinPie::V158(cIGZPieCanvas *c)
{
	if (!shapes.empty())
	{
		for (std::list<cHtmlCell *>::iterator it = shapes.begin(); it != shapes.end(); ++it)
			((cPieShape *)*it)->Draw(this, c);
	}
}

#pragma code_seg(".text$009B3647")
void cGZWinPie::V170()
{
	bool ok;
	float t;
	for (int32_t i = 0; i < 2; i++)
	{
		ok = true;
		if (f84[i] == gFloatUnset)
		{
			V174(i, &t);
			f84[i] = t;
		}
		else
			ok = false;
		if (f8C[i] == gFloatUnset)
		{
			V175(i, &t);
			f8C[i] = t;
		}
		else
			ok = false;
		if (ok)
		{
			if (f84[i] == f8C[i])
			{
				if (f8C[i] != gFloatMin)
					f8C[i] *= 1.1111112f;
				else
					f8C[i] = 1.0f;
			}
		}
		if (bA4[i] == 0x80)
		{
			float v = f8C[i] - f84[i];
			if (v < 10.0f)
			{
				if (v < 0.0001f)
					bA4[i] = 5;
				else if (v < 0.001f)
					bA4[i] = 4;
				else if (v < 0.01f)
					bA4[i] = 3;
				else if (v < 0.1f)
					bA4[i] = 2;
				else
					bA4[i] = 1;
			}
			else
				bA4[i] = 0;
		}
	}
	if (rect08.left == 0x7fffffff)
	{
		cRZRect tmp;
		V172(&tmp);
		SetRect08(&tmp);
	}
	if (rect30.left == 0x7fffffff)
	{
		cRZRect tmp;
		V171(&tmp);
		rect30 = tmp;
	}
	for (int32_t i = 0; i < 2; i++)
	{
		if (rectF4[i].left == 0x7fffffff)
		{
			cRZRect tmp;
			V173(i, &tmp);
			static_cast<cRZRect &>(rectF4[i]) = tmp;
		}
		if (f94[i] == gFloatUnset)
		{
			V176(i, &t);
			f94[i] = t;
		}
		if (f9C[i] == gFloatUnset)
		{
			V177(i, &t);
			f9C[i] = t;
		}
		V166(i);
	}
}

#pragma code_seg(".text$009B3A85")
void cGZWinPie::V155(cIGZPieCanvas *c, int32_t flags)
{
	cRZRect r1, r2;
	float x, y;
	if (!flags75[0] && !flags75[1])
		return;
	if (!c->Lock(0x8004))
		return;
	if ((flags & 1) && flags75[0])
	{
		int32_t bottom = rect08.bottom;
		r1.bottom = iA8[0] + bottom;
		if (flags79[0])
			r1.top = rect08.top;
		else
			r1.top = bottom;
		if (flags77[0])
		{
			r2.bottom = iB0[0] + bottom;
			if (flags7B[0])
				r2.top = rect08.top;
			else
				r2.top = bottom;
		}
		x = f84[0];
		for (; x <= f94[0] * 0.01f + f8C[0]; x += f94[0])
		{
			int32_t px = V160(0, x, 0);
			Slot43(c, px, r1.top, px, r1.bottom, (cIGZUnknown *)iB8, 1);
			if (flags77[0])
			{
				y = x;
				while ((y += f9C[0]) < x + f94[0])
				{
					r2.left = r2.right = V160(0, y, 0);
					Slot43(c, r2.left, r2.top, r2.right, r2.bottom, (cIGZUnknown *)iB8, 1);
				}
			}
		}
	}
	if ((flags & 2) && flags75[1])
	{
		int32_t left = rect08.left;
		r1.left = left - iA8[1];
		if (flags79[1])
			r1.right = rect08.right;
		else
			r1.right = left;
		if (flags77[1])
		{
			r2.left = left - iB0[1];
			if (flags7B[1])
				r2.right = rect08.right;
			else
				r2.right = left;
		}
		x = f84[1];
		for (; x <= f94[1] * 0.01f + f8C[1]; x += f94[1])
		{
			int32_t py = V160(1, x, 0);
			Slot43(c, r1.left, py, r1.right, py, (cIGZUnknown *)iB8, 1);
			if (flags77[1])
			{
				y = x;
				while ((y += f9C[1]) < x + f94[1])
				{
					r2.top = r2.bottom = V160(1, y, 0);
					Slot43(c, r2.left, r2.top, r2.right, r2.bottom, (cIGZUnknown *)iB8, 1);
				}
			}
		}
	}
	c->Unlock(0x8004);
}

#pragma code_seg(".text$009B7526")
cGZWinPie::cGZWinPie() :
	m04(1), rect08(0x7fffffff, 0x7fffffff, 0x7fffffff, 0x7fffffff), byte18(0),
	rect30(0x7fffffff, 0x7fffffff, 0x7fffffff, 0x7fffffff), obj40(0), int44(-0x7fffffff - 1),
	int48(0x20), m4C(1), int50(-1), b54(1), b55(1), int58(0), b5C(0), int60(0x12345678), b64(1),
	int68(0), obj6C(0), obj70(0), b74(false), obj80(0), iB8(0), buf148(0), cap14C(0)
{
	for (int32_t i = 0; i < 2; i++)
	{
		f84[i] = FLT_MIN;
		f8C[i] = FLT_MIN;
		f94[i] = FLT_MIN;
		f9C[i] = FLT_MIN;
		flags75[i] = true;
		flags77[i] = false;
		flags79[i] = true;
		flags7B[i] = false;
		iC4[i] = 0x7fffffff;
		bA4[i] = 0x80;
		iA8[i] = 4;
		iB0[i] = 2;
		obj11C[i] = 0;
		i124[i] = -0x7fffffff - 1;
		obj12C[i] = 0;
		i134[i] = -0x7fffffff - 1;
		i13C[i] = 0;
		rectF4[i].left = rectF4[i].top = rectF4[i].right = rectF4[i].bottom = 0x7fffffff;
	}
	m114 = 1;
	m118 = 0;
	mBC = 1;
	mC0 = 2;
	flags7D[0] = false;
	flags7D[1] = true;
	g144 = RZGetGraphicSystem()->ConvertRGBValueToNative(0xff, 0, 0xff);
}

#pragma code_seg(".text$009B7729")
cGZWinPie::~cGZWinPie()
{
	cGZWinPie::Shutdown();
}

// (a font name: a cRZString whose destructor the original expanded inline)
extern void __cdecl RZSTLFree(void *p);   // 0x0090CF63

struct cPieFontKey
{
	cPieFontKey(const char *s);   // 0x00408480
	~cPieFontKey()
	{
		*(void **)this = (void *)0x00A80810;
		if (buf)
			RZSTLFree(buf);
	}
	void *vptr;
	void *buf;
	uint32_t w[3];
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZUnknown *Load(const cPieFontKey &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc *RZGetPieFontSvc();   // 0x00913D22

#pragma code_seg(".text$009B7774")
void cGZWinPie::V151()
{
	int32_t i;
	if (obj40 == 0)
	{
		cIGZPieFontSvc *svc = RZGetPieFontSvc();
		if (svc)
		{
			cIGZUnknown *o = svc->Load(cPieFontKey("arial"), 0, 0x18, 0, 1);
			if (o == 0)
				o = svc->Load(cPieFontKey("helvetica"), 0, 0x18, 0, 1);
			if (o)
			{
				SetObject40(o, 0x80000000);
				o->Release();
			}
		}
	}
	for (i = 0; i < 2; i++)
	{
		if (obj11C[i] == 0)
		{
			cIGZPieFontSvc *svc2 = RZGetPieFontSvc();
			if (svc2)
			{
				cIGZUnknown *o2 = svc2->Load(cPieFontKey("arial"), 0, 0x10, 0, 1);
				if (o2 == 0)
					o2 = svc2->Load(cPieFontKey("helvetica"), 0, 0x10, 0, 1);
				if (o2)
				{
					SetObject11C(i, o2, 0x80000000);
					o2->Release();
				}
			}
		}
		if (obj12C[i] == 0)
		{
			cIGZPieFontSvc *svc3 = RZGetPieFontSvc();
			if (svc3)
			{
				cIGZUnknown *o3 = svc3->Load(cPieFontKey("arial"), 0, 0xe, 0, 1);
				if (o3 == 0)
					o3 = svc3->Load(cPieFontKey("helvetica"), 0, 0xe, 0, 1);
				if (o3)
				{
					SetObject12C(i, o3, 0x80000000);
					o3->Release();
				}
			}
		}
	}
	byte18 = 1;
}

#pragma code_seg(".text$009B286A")
cPieShapeObj::cPieShapeObj()
{
	obj = 0;
	x = 0;
	y = 0;
	flag = false;
}

#pragma code_seg(".text$009B2881")
cPieShapeObj::~cPieShapeObj()
{
	if (obj)
	{
		obj->Release();
		obj = 0;
	}
}

#pragma code_seg(".text$009B28A2")
void cPieShapeObj::SetObject(cIGZPieImage *img)
{
	if (img)
		img->AddRef();
	if (obj)
		obj->Release();
	obj = img;
}

#pragma code_seg(".text$009B4151")
void cPieShapeObj::Draw(cIGZWinPie *target, cIGZPieCanvas *c)
{
	cRZRect src = *obj->GetRect();
	cRZRect dst;
	dst.left = x;
	dst.top = y;
	dst.right = x - src.left + src.right;
	dst.bottom = y - src.top + src.bottom;
	if (flag && target)
	{
		cRZRect r;
		target->GetRect08(&r);
		dst.Offset(r.left, r.top);
	}
	if (c->Lock(0x8010))
	{
		target->Slot46(obj, c, &src, &dst);
		c->Unlock(0x8010);
	}
}

#pragma code_seg(".text$009B26CC")
void cPieShapeLine::Draw(cIGZWinPie *target, cIGZPieCanvas *c)
{
	if (c->Lock(0x8004))
	{
		target->Slot43(c, rect.left, rect.top, rect.right, rect.bottom, obj, v1c);
		c->Unlock(0x8004);
	}
}

#pragma code_seg(".text$009B40EB")
cPieShapeFill::cPieShapeFill()
{
	i20 = 0;
	i28 = -1;
	b18 = true;
	i1c = 1;
	b24 = false;
}

#pragma code_seg(".text$009B274F")
void cPieShapeFill::Draw(cIGZWinPie *target, cIGZPieCanvas *c)
{
	if (b24)
	{
		if (c->Lock(0x8001))
		{
			c->Slot18(i28, &rect);
			c->Unlock(0x8001);
		}
	}
	if (b18)
	{
		if (c->Lock(0x8008))
		{
			FUN_00931180(c, &rect, i20, i1c);
			c->Unlock(0x8008);
		}
	}
}

#pragma code_seg(".text$009B410B")
cPieShapeRadial::cPieShapeRadial()
{
	obj = 0;
	i1c = 1;
	b20 = true;
	b21 = false;
	i24 = 8;
	f28 = 0.7854f;
}

#pragma code_seg(".text$009B27BD")
void cPieShapeRadial::Draw(cIGZWinPie *target, cIGZPieCanvas *c)
{
	if (c->Lock(0x8004))
	{
		target->Slot43(c, rect.left, rect.top, rect.right, rect.bottom, obj, i1c);
		if (b20 || b21)
		{
			if (rect.left == rect.right && rect.top == rect.bottom)
				rect.right++;
			double dx = rect.left - rect.right;
			int32_t dy = rect.top - rect.bottom;
			sqrt(dx * dx + dy * dy);
			tan(f28);
		}
		c->Unlock(0x8004);
	}
}
#pragma code_seg()