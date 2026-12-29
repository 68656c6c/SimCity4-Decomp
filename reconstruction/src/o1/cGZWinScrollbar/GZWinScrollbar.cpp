// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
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

// (the value slots used here; each type has GetVal(), GetVal(&) and SetVal)
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
	virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
	virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void SetValUint8(uint8_t value) = 0;     // slot 14
	virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
	virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual void Slot24() = 0; virtual void Slot25() = 0;
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual void Slot27() = 0; virtual void Slot28() = 0;
	virtual void SetValSint32(int32_t value) = 0;    // slot 29
};

class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
	virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
	virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
	virtual void Slot12(); virtual void Slot13();
	virtual void SetValUint8(uint8_t value);
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
	virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
	virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
	virtual void Slot24(); virtual void Slot25();
	virtual void SetValUint32(uint32_t value);
	virtual void Slot27(); virtual void Slot28();
	virtual void SetValSint32(int32_t value);
private:
	uint8_t data[0x14 - 4];
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

// (cRZSysServPtr, under a name of its own as elsewhere: these calls go to the
// game-code copies of its constructors and of its destructor, 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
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

// ---- cGZWinSlider (name from the Mac build symbols and the interface ID
// 0x21325207 = cIGZWinSlider): a slider with a thumb. Second base
// cIGZWinSlider at +0xD8.

class cIGZSliderImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void GetRect(cRZRect *out) = 0;   // slot 11
	virtual const cRZRect *GetRectPtr() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cIGZWinSlider : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual void SetMinimumValue(int32_t value) = 0;
	virtual int32_t GetMinimumValue() = 0;
	virtual void SetMaximumValue(int32_t value) = 0;
	virtual int32_t GetMaximumValue() = 0;
	virtual void SetDirection(int32_t direction) = 0;
	virtual void GetDirection(int32_t *direction) = 0;
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImage(cIGZSliderImage **image, cRZRect *area) = 0;
};

class cGZWinSlider : public cGZWin, public cIGZWinSlider
{
public:
	cGZWinSlider();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinSlider();
	virtual bool ConvertCursorPositionToPercentage(float *percentage, int32_t x, int32_t z);   // slot 151
	virtual void CalculateThumbPosition();                                                       // 152
	virtual void CalculateAllMetrics();                                                          // 153
	virtual int32_t GetThumbWidth();                                                             // 154
	virtual int32_t GetThumbHeight();                                                            // 155
	virtual bool SetPercentage(float percentage);                                                // 156
	virtual cIGZWin *AsIGZWin();
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual void SetMinimumValue(int32_t value);
	virtual int32_t GetMinimumValue();
	virtual void SetMaximumValue(int32_t value);
	virtual int32_t GetMaximumValue();
	virtual void SetDirection(int32_t direction);
	virtual void GetDirection(int32_t *direction);
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImage(cIGZSliderImage **image, cRZRect *area);
	bool PaintFlat();         // 0x009C3381
	bool PaintImage();        // 0x009C34A3

protected:
	int32_t direction;                         // +0xDC (1 horizontal, 2 vertical)
	int32_t minValue;                          // +0xE0
	int32_t maxValue;                          // +0xE4
	float percentage;                          // +0xE8
	int32_t thumbStart;                        // +0xEC
	int32_t thumbPos;                          // +0xF0
	int32_t thumbEnd;                          // +0xF4
	int32_t thumbExtent;                       // +0xF8
	int32_t thumbLeft, thumbTop, thumbRight, thumbBottom;   // +0xFC
	bool busy;                                 // +0x10C
	cIGZSliderImage *image;                    // +0x110
	cRZRect imageArea;                         // +0x114
};

class cRZTimer
{
public:
	cRZTimer(int mode);
	~cRZTimer();
	uint32_t GetElapsedTime();   // 0x00890198
private:
	uint32_t data[6];
};

class cSpinTimer : public cRZTimer
{
public:
	cSpinTimer(int mode);   // 0x0088FEDF
	~cSpinTimer();          // 0x00A6D837
	void Start();           // 0x0089058F
};

class cIGZWinScrollbarX : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZWinSlider *AsIGZWinSlider() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetOrientation(int32_t o) = 0;
	virtual int32_t GetOrientation() = 0;
	virtual bool SetPageSize(int32_t size) = 0;
	virtual uint32_t GetPageSize() = 0;
	virtual bool SetLineSize(int32_t size) = 0;
	virtual uint32_t GetLineSize() = 0;
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages) = 0;
	virtual void GetLineAndPageCount(uint32_t *lines, uint32_t *pages) = 0;
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra) = 0;
	virtual bool GetMinMaxInfo(cRZRect *rect) = 0;
};

class cGZWinScrollbar : public cGZWinSlider, public cIGZWinScrollbarX
{
public:
	cGZWinScrollbar();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinScrollbar();
	virtual void CalculateAllMetrics();
	virtual void MoveLinePrevious();                                   // 157
	virtual void MoveLineNext();
	virtual void MovePagePrevious();
	virtual void MovePageNext();
	virtual bool DoCursorPositionHitTest(int32_t *part, int32_t x, int32_t z);   // 161
	virtual int32_t GetPrevNextButtonWidth();
	virtual int32_t GetPrevNextButtonHeight();
	virtual int32_t GetCurrentLine();
	virtual int32_t GetValueOfGivenLine(uint32_t line);
	virtual int32_t GetCurrentPage();
	virtual int32_t GetValueOfGivenPage(uint32_t page);
	virtual cIGZWin *AsIGZWin();
	virtual cIGZWinSlider *AsIGZWinSlider();
	virtual bool SetValue(int32_t value);
	virtual int32_t GetValue();
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetOrientation(int32_t o);
	virtual int32_t GetOrientation();
	virtual bool SetPageSize(int32_t size);
	virtual uint32_t GetPageSize();
	virtual bool SetLineSize(int32_t size);
	virtual uint32_t GetLineSize();
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages);
	virtual void GetLineAndPageCount(uint32_t *lines, uint32_t *pages);
	virtual bool SetImage(cIGZSliderImage *image, const cRZRect *area);
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra);
	virtual bool GetMinMaxInfo(cRZRect *rect);
	bool PaintImageSB();   // 0x009C40F4
	bool PaintFlatSB();    // 0x009C4342
protected:
	uint32_t lineCount;    // +0x128
	uint32_t pageCount;    // +0x12C
	cSpinTimer timer;      // +0x130
	int32_t hitPart;       // +0x148
	bool pressed;          // +0x14C
};

extern const float gFloatMin;

#pragma code_seg(".text$009C38CD")
cGZWinScrollbar::~cGZWinScrollbar()
{
}

#pragma code_seg(".text$009C38FD")
bool cGZWinScrollbar::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x61325A2D)
		return cGZWinSlider::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinScrollbarX *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C392A")
bool cGZWinScrollbar::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	if (DoCursorPositionHitTest(&hitPart, x, z))
	{
		pressed = true;
		if (CaptureMouse())
		{
			timer.Start();
			InvalidateSelfAndParents();
			int32_t part = hitPart;
			if (part == 1)
				MoveLinePrevious();
			else if (part == 2)
				MoveLineNext();
			else if (part == 3)
				MovePagePrevious();
			else if (part == 4)
				MovePageNext();
		}
	}
	return true;
}

#pragma code_seg(".text$009C39BB")
bool cGZWinScrollbar::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	float percent;
	if (IsMouseCaptured())
	{
		ReleaseMouse();
		if (hitPart == 5)
		{
			if (ConvertCursorPositionToPercentage(&percent, x, z))
				SetPercentage(percent);
		}
		hitPart = 0;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C3A1C")
bool cGZWinScrollbar::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	float percent;
	int32_t part;
	if (IsMouseCaptured())
	{
		if (hitPart == 5)
		{
			if (ConvertCursorPositionToPercentage(&percent, x, z))
				SetPercentage(percent);
		}
		else
		{
			if (!DoCursorPositionHitTest(&part, x, z))
				pressed = false;
			else
				pressed = (part == hitPart);
		}
	}
	return true;
}

#pragma code_seg(".text$009C3A92")
void cGZWinScrollbar::MoveLinePrevious()
{
	if (lineCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue) / lineCount;
		SetValue(GetValue() - step);
	}
}

#pragma code_seg(".text$009C3ACA")
void cGZWinScrollbar::MoveLineNext()
{
	if (lineCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue) / lineCount;
		SetValue(GetValue() + step);
	}
}

#pragma code_seg(".text$009C3B02")
void cGZWinScrollbar::MovePagePrevious()
{
	if (pageCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue + 1) / pageCount;
		SetValue(GetValue() - step);
	}
}

#pragma code_seg(".text$009C3B3B")
void cGZWinScrollbar::MovePageNext()
{
	if (pageCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue + 1) / pageCount;
		SetValue(GetValue() + step);
	}
}

#pragma code_seg(".text$009C3B74")
void cGZWinScrollbar::SetLineAndPageCount(uint32_t lines, uint32_t pages)
{
	lineCount = lines ? lines : (maxValue - minValue);
	if (!pages)
		pageCount = 1;
	else
		pageCount = pages;
	CalculateAllMetrics();
}

#pragma code_seg(".text$009C3BAA")
void cGZWinScrollbar::GetLineAndPageCount(uint32_t *lines, uint32_t *pages)
{
	*lines = lineCount;
	*pages = pageCount;
}

#pragma code_seg(".text$009C3E16")
void cGZWinScrollbar::CalculateAllMetrics()
{
	if (direction == 1)
	{
		thumbStart = GetPrevNextButtonWidth();
		thumbEnd = GetW() - GetPrevNextButtonWidth() - GetThumbWidth();
	}
	else
	{
		thumbStart = GetPrevNextButtonHeight();
		thumbEnd = GetH() - GetPrevNextButtonHeight() - GetThumbHeight();
	}
	CalculateThumbPosition();
}

#pragma code_seg(".text$009C3E9D")
int32_t cGZWinScrollbar::GetPrevNextButtonWidth()
{
	return GetThumbWidth();
}

#pragma code_seg(".text$009C3EA5")
int32_t cGZWinScrollbar::GetPrevNextButtonHeight()
{
	return GetThumbHeight();
}

#pragma code_seg(".text$009C3EAD")
bool cGZWinScrollbar::SetValue(int32_t value)
{
	return cGZWinSlider::SetValue(value);
}

#pragma code_seg(".text$009C3EB2")
int32_t cGZWinScrollbar::GetValue()
{
	return cGZWinSlider::GetValue();
}

#pragma code_seg(".text$009C3EB7")
cIGZWinSlider *cGZWinScrollbar::AsIGZWinSlider()
{
	return this;
}

#pragma code_seg(".text$009C3EC7")
bool cGZWinScrollbar::SetOrientation(int32_t o)
{
	switch (o)
	{
	case 1:
		direction = 1;
		break;
	case 2:
		direction = 2;
		break;
	default:
		direction = 0;
		break;
	}
	return true;
}

#pragma code_seg(".text$009C3EEC")
int32_t cGZWinScrollbar::GetOrientation()
{
	switch (direction)
	{
	case 1:
		return 1;
	case 2:
		return 2;
	}
	return 0;
}

#pragma code_seg(".text$009C3F00")
bool cGZWinScrollbar::SetPageSize(int32_t size)
{
	if (size == 0)
		return false;
	pageCount = (maxValue - minValue) / size;
	CalculateAllMetrics();
	return true;
}

#pragma code_seg(".text$009C3F2F")
uint32_t cGZWinScrollbar::GetPageSize()
{
	if (pageCount == 0)
		return 0;
	return (uint32_t)(maxValue - minValue + 1) / pageCount;
}

#pragma code_seg(".text$009C3F48")
bool cGZWinScrollbar::SetLineSize(int32_t size)
{
	if (size == 0)
		return false;
	lineCount = (maxValue - minValue) / size;
	CalculateAllMetrics();
	return true;
}

#pragma code_seg(".text$009C3F77")
uint32_t cGZWinScrollbar::GetLineSize()
{
	if (lineCount == 0)
		return 0;
	return (uint32_t)(maxValue - minValue) / lineCount;
}

#pragma code_seg(".text$009C3F8F")
bool cGZWinScrollbar::SetMinMax(int32_t min, int32_t max)
{
	SetMinimumValue(min);
	SetMaximumValue(max);
	return true;
}

#pragma code_seg(".text$009C3FAF")
bool cGZWinScrollbar::GetMinMax(int32_t *min, int32_t *max)
{
	*min = minValue;
	*max = maxValue;
	return true;
}

#pragma code_seg(".text$009C3FD9")
bool cGZWinScrollbar::GetImageX(cRZRect *area, cIGZSliderImage **outImage, int32_t *extra)
{
	*area = imageArea;
	*outImage = image;
	*extra = 0;
	return *outImage != NULL;
}

#pragma code_seg(".text$009C4004")
bool cGZWinScrollbar::GetMinMaxInfo(cRZRect *rect)
{
	if (direction == 1)
	{
		rect->left = GetThumbWidth() * 3;
		rect->top = GetThumbHeight();
		rect->right = 0xFFFF;
		rect->bottom = GetThumbHeight();
	}
	else if (direction == 2)
	{
		rect->left = GetThumbWidth();
		rect->top = GetThumbHeight() * 3;
		rect->right = GetThumbWidth();
		rect->bottom = 0xFFFF;
	}
	else
		return false;
	return true;
}

#pragma code_seg(".text$009C453D")
bool cGZWinScrollbar::GZPaint()
{
	if (IsMouseCaptured() && pressed && hitPart >= 1 && hitPart <= 4)
	{
		if (timer.GetElapsedTime() > 200)
		{
			if (hitPart == 1)
				MoveLinePrevious();
			else if (hitPart == 2)
				MoveLineNext();
			else if (hitPart == 3)
				MovePagePrevious();
			else if (hitPart == 4)
				MovePageNext();
			timer.Start();
		}
		InvalidateSelfAndParents();
	}
	if (image)
		PaintImageSB();
	else
		PaintFlatSB();
	return true;
}

#pragma code_seg(".text$009C46AF")
cGZWinScrollbar::cGZWinScrollbar()
	: timer(4)
{
	hitPart = 0;
	flags &= ~0x8000;
	thumbExtent = 0;
	lineCount = pageCount = maxValue - minValue;
	pressed = true;
}

#pragma code_seg(".text$009C471E")
static cIGZUnknown *CreateClass61325A2E()
{
	return static_cast<cIGZWinScrollbarX *>(new cGZWinScrollbar);
}

#pragma code_seg()
