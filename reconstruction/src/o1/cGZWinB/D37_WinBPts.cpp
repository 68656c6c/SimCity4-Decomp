// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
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

#include <vector>
#include "cIGZFontService.h"

// ---- a colour-outlined window (name inferred), laid out as cIGZWinB (+0), cGZWin (+4)
cIGZFontService *RZGetFontService();   // 0x00913C72

struct cPoint2 { cPoint2(); int32_t x, y; };   // ctor 0x00441A50

// (a 4-byte element with out-of-line copy, assignment and destructor)
typedef std::list<int> cItem;

class cIGZWinB : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetStyle(uint32_t style) = 0;   // slot 3
	virtual uint32_t GetStyle() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetColor0Native() = 0;
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetColor1Native(uint32_t color) = 0;
	virtual uint32_t GetColor1Native() = 0;
	virtual uint32_t GetColor2Native() = 0;
	virtual void SetColor2Native(uint32_t color) = 0;
	virtual void Slot13() = 0;
	virtual void AutoSize(bool grow) = 0;
	virtual void GetRect(cRZRect *out) = 0;
	virtual int32_t GetPointCount() = 0;
	virtual bool GetPoints(cPoint2 *out) = 0;
	virtual cIGZWin *AsIGZWin() = 0;
};

class cGZWinB : public cIGZWinB, public cGZWin
{
public:
	cGZWinB();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual void SetFillColor(uint32_t color);
	virtual bool GZPaint();
	virtual ~cGZWinB();
	virtual void SetStyle(uint32_t newStyle);
	virtual uint32_t GetStyle();
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);
	virtual uint32_t GetColor0Native();
	virtual void SetColor1Native(uint32_t color);
	virtual uint32_t GetColor1Native();
	virtual uint32_t GetColor2Native();
	virtual void SetColor2Native(uint32_t color);
	virtual void Slot13();
	virtual void AutoSize(bool grow);
	virtual void GetRect(cRZRect *out);
	virtual int32_t GetPointCount();
	virtual bool GetPoints(cPoint2 *out);
	virtual cIGZWin *AsIGZWin();
	void ResetItems();   // 0x009CBE10
	void BuildItems();   // 0x009CBEEE
	bool SetPointsImpl(int32_t n, const cPoint2 *pts, bool autosize, bool shrink);   // 0x009CC050 (slot 13)

protected:
	uint32_t style;        // +0xDC
	uint32_t color1;       // +0xE0 (0xFFrrggbb)
	uint32_t color2;       // +0xE4
	int32_t pointCount;    // +0xE8
	cPoint2 *points;       // +0xEC
	bool built;            // +0xF0
	cRZRect rect;          // +0xF4
	std::vector<cItem> items;   // +0x104
};

#pragma code_seg(".text$009CC050")
bool cGZWinB::SetPointsImpl(int32_t n, const cPoint2 *pts, bool autosize, bool shrink)
{
	int32_t split = 0;
	delete points;
	pointCount = n;
	points = new cPoint2[n];
	style |= 0x10;
	rect.left = 0x7FFFFFFF;
	rect.top = 0x7FFFFFFF;
	rect.right = 0x80000000;
	{ int32_t *q = &rect.bottom; *q = 0x80000000; }
	int32_t k = 0;
	for (n = 0; n < pointCount; n++)
	{
		if (pts[n].y < pts[k].y || (pts[n].y == pts[k].y && pts[n].x < pts[k].x))
		{
			split = n;
			k = n;
		}
		if (pts[n].x < rect.left)
			rect.left = pts[n].x;
		if (pts[n].y < rect.top)
			rect.top = pts[n].y;
		if (pts[n].x > rect.right)
			rect.right = pts[n].x;
		if (pts[n].y > rect.bottom)
			rect.bottom = pts[n].y;
	}
	for (n = split; n < pointCount; n++)
		points[n - split] = pts[n];
	for (n = 0; n < split; n++)
		points[pointCount - split + n] = pts[n];
	if (autosize)
		AutoSize(shrink);
	ResetItems();
	BuildItems();
	InvalidateSelf();
	return true;
}

#pragma code_seg()
