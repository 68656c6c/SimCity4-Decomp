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

// ---- cGZWinSlider_009C4342 (name from the Mac build symbols and the interface ID
// 0x21325207 = cIGZWinSlider): a slider with a thumb. Second base
// cIGZWinSlider at +0xD8.

class cIGZSliderImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void GetRect_009C4342(cRZRect *out) = 0;   // slot 11
	virtual const cRZRect *GetRectPtr() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA_009C4342 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C4342 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

class cIGZWinSlider : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual void SetMinimumValue_009C4342(int32_t value) = 0;
	virtual int32_t GetMinimumValue_009C4342() = 0;
	virtual void SetMaximumValue_009C4342(int32_t value) = 0;
	virtual int32_t GetMaximumValue_009C4342() = 0;
	virtual void SetDirection_009C4342(int32_t direction) = 0;
	virtual void GetDirection_009C4342(int32_t *direction) = 0;
	virtual bool SetImage_009C4342(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImage_009C4342(cIGZSliderImage **image, cRZRect *area) = 0;
};

class cGZWinSlider_009C4342 : public cGZWin, public cIGZWinSlider
{
public:
	cGZWinSlider_009C4342();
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
	virtual ~cGZWinSlider_009C4342();
	virtual bool ConvertCursorPositionToPercentage_009C4342(float *percentage, int32_t x, int32_t z);   // slot 151
	virtual void CalculateThumbPosition_009C4342();                                                       // 152
	virtual void CalculateAllMetrics_009C4342();                                                          // 153
	virtual int32_t GetThumbWidth_009C4342();                                                             // 154
	virtual int32_t GetThumbHeight_009C4342();                                                            // 155
	virtual bool SetPercentage_009C4342(float percentage);                                                // 156
	virtual cIGZWin *AsIGZWin();
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual void SetMinimumValue_009C4342(int32_t value);
	virtual int32_t GetMinimumValue_009C4342();
	virtual void SetMaximumValue_009C4342(int32_t value);
	virtual int32_t GetMaximumValue_009C4342();
	virtual void SetDirection_009C4342(int32_t direction);
	virtual void GetDirection_009C4342(int32_t *direction);
	virtual bool SetImage_009C4342(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImage_009C4342(cIGZSliderImage **image, cRZRect *area);
	bool PaintFlat_009C4342();         // 0x009C3381
	bool PaintImage_009C4342();        // 0x009C34A3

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

class cRZTimer_009C4342
{
public:
	cRZTimer_009C4342(int mode);
	~cRZTimer_009C4342();
	uint32_t GetElapsedTime_009C4342();   // 0x00890198
private:
	uint32_t data[6];
};

class cSpinTimer : public cRZTimer_009C4342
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

class cGZWinScrollbar_009C4342 : public cGZWinSlider_009C4342, public cIGZWinScrollbarX
{
public:
	cGZWinScrollbar_009C4342();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinScrollbar_009C4342();
	virtual void CalculateAllMetrics_009C4342();
	virtual void MoveLinePrevious_009C4342();                                   // 157
	virtual void MoveLineNext_009C4342();
	virtual void MovePagePrevious_009C4342();
	virtual void MovePageNext_009C4342();
	virtual bool DoCursorPositionHitTest_009C4342(int32_t *part, int32_t x, int32_t z);   // 161
	virtual int32_t GetPrevNextButtonWidth_009C4342();
	virtual int32_t GetPrevNextButtonHeight_009C4342();
	virtual int32_t GetCurrentLine_009C4342();
	virtual int32_t GetValueOfGivenLine_009C4342(uint32_t line);
	virtual int32_t GetCurrentPage_009C4342();
	virtual int32_t GetValueOfGivenPage_009C4342(uint32_t page);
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
	virtual bool SetImage_009C4342(cIGZSliderImage *image, const cRZRect *area);
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area);
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra);
	virtual bool GetMinMaxInfo(cRZRect *rect);
	bool PaintImageSB_009C4342();   // 0x009C40F4
	bool PaintFlatSB();    // 0x009C4342
protected:
	uint32_t lineCount;    // +0x128
	uint32_t pageCount;    // +0x12C
	cSpinTimer timer;      // +0x130
	int32_t hitPart;       // +0x148
	bool pressed;          // +0x14C
};

extern const float gFloatMin_009C4342;

#pragma code_seg()

#pragma code_seg(".text$009C4342")
bool cGZWinScrollbar_009C4342::PaintFlatSB()
{
	int32_t thumbWidth = GetThumbWidth_009C4342();
	int32_t thumbHeight = GetThumbHeight_009C4342();
	cRZRect r;
	if (direction == 1)
	{
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, rect24.top, rect24.left + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
		int32_t right = rect24.right - thumbWidth;
		member6C->SetColor(~GetFillColorRGB());
		r.Set(rect24.left + thumbWidth, rect24.top, right, rect24.top + thumbHeight);
		member6C->Fill(r);
		member6C->SetColor(GetFillColorRGB());
		r.Set(right, rect24.top, right + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
	r.Set(thumbLeft + rect24.left, rect24.top, thumbLeft + rect24.left + thumbWidth, rect24.top + thumbHeight);
	member6C->Fill(r);
	}
	else
	{
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, rect24.top, rect24.left + thumbWidth, rect24.top + thumbHeight);
		member6C->Fill(r);
		int32_t bottom = rect24.bottom - thumbHeight;
		member6C->SetColor(~GetFillColorRGB());
		r.Set(rect24.left, rect24.top + thumbHeight, rect24.left + thumbWidth, bottom);
		member6C->Fill(r);
		member6C->SetColor(GetFillColorRGB());
		r.Set(rect24.left, bottom, rect24.left + thumbWidth, bottom + thumbHeight);
		member6C->Fill(r);
	r.Set(rect24.left, thumbTop + rect24.top, rect24.left + thumbWidth, thumbTop + rect24.top + thumbHeight);
	member6C->Fill(r);
	}
	return true;
}

#pragma code_seg()
// submitted: noratheexplora
// improves: 009C4342
// needs-merge-with: src/o1/cGZWinScrollbar_009C4342/GZWinScrollbar.cpp
// submitted: noratheexplora
