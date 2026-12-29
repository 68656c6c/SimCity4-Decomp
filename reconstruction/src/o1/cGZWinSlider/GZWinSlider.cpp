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
	virtual void Unused03() = 0;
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
	void PaintFlat();         // 0x009C3381
	void PaintImage();        // 0x009C34A3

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

#pragma code_seg(".text$009C2E0E")
bool cGZWinSlider::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x21325207)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinSlider *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C2E47")
bool cGZWinSlider::Init()
{
	if (!IsInitialized())
		CalculateAllMetrics();
	return cGZWin::Init();
}

#pragma code_seg(".text$009C2E65")
bool cGZWinSlider::Shutdown()
{
	if (image)
	{
		image->Release();
		image = NULL;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C2E86")
bool cGZWinSlider::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	if (CaptureMouse())
	{
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C2F35")
bool cGZWinSlider::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C32B0")
void cGZWinSlider::SetMaximumValue(int32_t newMax)
{
	maxValue = newMax;
	CalculateAllMetrics();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C3286")
void cGZWinSlider::SetMinimumValue(int32_t newMin)
{
	minValue = newMin;
	CalculateAllMetrics();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C32D6")
bool cGZWinSlider::GetImage(cIGZSliderImage **outImage, cRZRect *area)
{
	*outImage = image;
	*area = imageArea;
	return true;
}

#pragma code_seg(".text$009C2F78")
void cGZWinSlider::CalculateAllMetrics()
{
	if (direction == 1)
	{
		thumbStart = thumbExtent;
		thumbEnd = GetW() - thumbExtent - GetThumbWidth();
	}
	else
	{
		thumbStart = GetH() - thumbExtent - GetThumbHeight();
		thumbEnd = thumbExtent;
	}
	CalculateThumbPosition();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C37DA")
int32_t cGZWinSlider::GetThumbWidth()
{
	if (image)
		return imageArea.Width();
	if (direction == 1)
		return GetH();
	return GetW();
}

#pragma code_seg(".text$009C3809")
int32_t cGZWinSlider::GetThumbHeight()
{
	if (image)
		return imageArea.bottom - imageArea.top;
	if (direction == 1)
		return GetH();
	return GetW();
}

#pragma code_seg(".text$009C3623")
bool cGZWinSlider::GZPaint()
{
	if (image)
		PaintImage();
	else
		PaintFlat();
	return true;
}

#pragma code_seg(".text$009C2DF9")
cGZWinSlider::~cGZWinSlider()
{
}

#pragma code_seg(".text$009C331A")
void cGZWinSlider::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	if (image)
	{
		if (direction == 2)
			cGZWin::SetArea(left, top, imageArea.Width() + left, bottom);
		else if (direction == 1)
			cGZWin::SetArea(left, top, right, (imageArea.bottom - imageArea.top) + top);
	}
	else
		cGZWin::SetArea(left, top, right, bottom);
	CalculateAllMetrics();
}

#pragma code_seg(".text$009C3836")
cGZWinSlider::cGZWinSlider()
	: direction(2), minValue(0), maxValue(0x20), percentage(0.0f), thumbStart(0), thumbPos(0),
	  thumbEnd(0), thumbExtent(0), busy(false), image(NULL)
{
	flags &= ~0x8000;
	cGZWinSlider::SetArea(0, 0, 0x20, 0x60);
}

#pragma code_seg(".text$009C2EC9")
bool cGZWinSlider::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		ReleaseMouse();
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			SendMsg(notificationTarget, 3, 0x887113A4, GetID(), 0);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C312D")
int32_t cGZWinSlider::GetValue()
{
	return (int32_t)((float)(maxValue - minValue) * percentage + 0.5f) + minValue;
}

#pragma code_seg()
