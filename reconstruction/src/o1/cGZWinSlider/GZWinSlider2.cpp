// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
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

extern const float gFloatMin;   // 0x00A81054
extern const float gFloatMax;   // 0x00A81228

#pragma code_seg(".text$009C32AC")
int32_t cGZWinSlider::GetMinimumValue()
{
	return minValue;
}

#pragma code_seg(".text$009C2FF9")
void cGZWinSlider::CalculateThumbPosition()
{
	if (maxValue - minValue == 0)
		thumbPos = thumbStart;
	else if (direction == 1)
		thumbPos = (int32_t)((float)(thumbEnd - thumbStart) * percentage) + thumbStart;
	else
		thumbPos = thumbStart - (int32_t)((float)(thumbStart - thumbEnd) * percentage);
	if (direction == 1)
	{
		thumbLeft = thumbPos;
		thumbRight = GetThumbWidth() + thumbLeft;
		thumbTop = GetH() / 2 - GetThumbHeight() / 2;
		thumbBottom = GetThumbHeight() + thumbTop;
	}
	else
	{
		thumbLeft = GetW() / 2 - GetThumbWidth() / 2;
		thumbRight = GetThumbWidth() + thumbLeft;
		thumbTop = thumbPos;
		thumbBottom = GetThumbHeight() + thumbTop;
	}
}

#pragma code_seg(".text$009C3153")
bool cGZWinSlider::SetValue(int32_t value)
{
	if (busy)
		return false;
	busy = true;
	if (value == GetValue())
	{
		busy = false;
		return false;
	}
	if (value > maxValue)
		value = maxValue;
	if (value < minValue)
		value = minValue;
	percentage = (float)(value - minValue) / (maxValue - minValue);
	CalculateThumbPosition();
	SendMsg(notificationTarget, 3, 0x887113A3, GetID(), 0);
	busy = false;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C31E7")
bool cGZWinSlider::SetPercentage(float value)
{
	if (busy)
		return false;
	busy = true;
	if (value == percentage)
	{
		busy = false;
		return false;
	}
	if (value < gFloatMin)
		value = 0.0f;
	if (value > gFloatMax)
		value = 1.0f;
	percentage = value;
	CalculateThumbPosition();
	SendMsg(notificationTarget, 3, 0x887113A3, GetID(), 0);
	busy = false;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C3381")
bool cGZWinSlider::PaintFlat()
{
	member6C->SetColor(GetFillColorRGB());
	member6C->Fill(rect24);
	member6C->SetColor(~GetFillColorRGB());
	if (direction == 1)
		member6C->Line(thumbExtent + rect24.left, GetH() / 2 + rect24.top, rect24.right - thumbExtent, GetH() / 2 + rect24.top);
	else
		member6C->Line(GetW() / 2 + rect24.left, thumbExtent + rect24.top, rect24.right - GetW() / 2, rect24.bottom - thumbExtent - 1);
	int32_t l = thumbLeft + rect24.left;
	int32_t t = thumbTop + rect24.top;
	int32_t b = GetThumbHeight() + t;
	int32_t r = GetThumbWidth() + l;
	cRZRect rc(l, t, r, b);
	member6C->Fill(rc);
	return true;
}

#pragma code_seg(".text$009C363B")
bool cGZWinSlider::ConvertCursorPositionToPercentage(float *outPercentage, int32_t x, int32_t z)
{
	int32_t range = thumbEnd - thumbStart;
	int32_t v;
	if (direction == 1)
		v = x - GetThumbWidth() / 2;
	else
		v = z - GetThumbHeight() / 2;
	if (range >= 0)
		v = std::min(std::max(thumbStart, v), thumbEnd);
	else
		v = std::min(std::max(thumbEnd, v), thumbStart);
	*outPercentage = (float)(v - thumbStart) / (thumbEnd - thumbExtent * 2 - thumbStart);
	return true;
}

#pragma code_seg(".text$009C36E7")
bool cGZWinSlider::SetImage(cIGZSliderImage *newImage, const cRZRect *area)
{
	bool result = false;
	cRZRect r;
	if (newImage)
		newImage->AddRef();
	if (image)
		image->Release();
	image = newImage;
	if (newImage)
		newImage->GetRect(&r);
	else
	{
		imageArea.left = 0;
		imageArea.top = 0;
		imageArea.right = 0x10;
		imageArea.bottom = 0x10;
	}
	if (area)
		r = *area;
	switch (direction)
	{
	case 1:
		if (image)
		{
			imageArea.left = r.left;
			imageArea.top = r.top;
			imageArea.right = (r.right - r.left) / 4;
			imageArea.bottom = r.bottom - r.top;
		}
		SetH(imageArea.bottom - imageArea.top);
		result = true;
		break;
	case 2:
		if (image)
		{
			imageArea.left = r.left;
			imageArea.top = r.top;
			imageArea.right = r.right - r.left;
			imageArea.bottom = (r.bottom - r.top) / 4;
		}
		SetW(imageArea.right - imageArea.left);
		result = true;
		break;
	}
	return result;
}


#pragma code_seg()
