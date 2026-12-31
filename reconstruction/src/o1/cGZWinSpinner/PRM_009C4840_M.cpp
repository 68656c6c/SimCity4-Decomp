// flags: o1
// cGZWin (name inferred): the framework's window base class behind_009C4840 the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "models/RZSysServPtr.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZWinMgr.h"
#include "cIGZFontService.h"
#include "cGZWin.h"
#include "cIGZSpinnerFont.h"
#include "cIGZSpinnerImage.h"
#include "cIGZVariant.h"
#include "cIGZWinSpinner.h"
#include "cRZTimer.h"

// (a packed colour, opaque white unless set)
struct cRZColor32_009C4840
{
	cRZColor32_009C4840() : value(0xFFFFFFFF) {}
	operator uint32_t() const { return value; }
	cRZColor32_009C4840 &operator=(uint32_t v) { value = v; return *this; }
	uint32_t value;
};

class cIGZKeyboard_009C4840;

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade_009C4840 : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

typedef bool (*EnumChildrenCallback)(cIGZWin *parent, uint32_t id, void *object, void *context);
typedef bool (*SortChildrenCallback)(cIGZWin *a, cIGZWin *b, void *context);
typedef bool (*EnumParamsCallback)(cIGZWin *win, uint32_t key, cIGZVariant *value, void *context);

// the children, with a count of walks in progress: a list replaced while it

struct cGZPixelFormat_009C4840
{
	cGZPixelFormat_009C4840(int32_t type);   // 0x0044A490
	cGZPixelFormat_009C4840(const cGZPixelFormat_009C4840 &other);
	int32_t type;
	uint32_t bitsPerPixel;
};

// (a drawing target at +0x64)
class cIGZWinSurface_009C4840 : public cIGZUnknown
{
public:
	virtual bool Create(int32_t width, int32_t height, cGZPixelFormat_009C4840 format) = 0;   // slot 3
	virtual void Reset() = 0;                      // slot 4
	virtual void Unused05() = 0;
	virtual bool Lock(uint32_t flags) = 0;     // slot 6
	virtual void Unlock(uint32_t flags) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void SetEffect(void *effect) = 0;     // slot 23
	virtual bool IsValid() = 0;                    // slot 24
	virtual bool Plot(int32_t a, int32_t b) = 0;   // slot 25
	virtual void Unused26() = 0;
	virtual void ClearEffect() = 0;                // slot 27
};

cIGZWinMgr *RZGetWinMgr();   // 0x00913C46

// (the graphics system and draw buffers make colours: slots 34 and 30)

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

class cIGZWinSurfaceFactory_009C4840 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual bool CreateSurface(cIGZWinSurface_009C4840 **surface, int32_t width, int32_t height, uint32_t flags) = 0;   // slot 5
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZWinSurfaceFactory_009C4840, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a drawing context: the slots used here)
class cIGZWinDraw_009C4840 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void SetColor(uint32_t color) = 0;   // slot 21
	virtual void Unused22() = 0; virtual void Unused23() = 0; virtual void Unused24() = 0;
	virtual void Unused25() = 0; virtual void Unused26() = 0; virtual void Unused27() = 0;
	virtual void Unused28() = 0; virtual void Unused29() = 0; virtual void Unused30() = 0;
	virtual void Unused31() = 0; virtual void Unused32() = 0; virtual void Unused33() = 0;
	virtual void DrawLine(int32_t x1, int32_t y1, int32_t x2, int32_t y2) = 0;   // slot 34
	virtual void FillRect(const cRZRect *rect) = 0;   // slot 35
	virtual void Unused36() = 0; virtual void Unused37() = 0;
	virtual void Blit(cIGZUnknown *bitmap, const cRZRect *src, const cRZRect *dst) = 0;   // slot 38
};

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels_009C4840 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZWinDraw_009C4840 *GetPixels() = 0;   // slot 4
};

// (an unidentified framework service: slot 32 looks up an effect by ID)
class cIGZDrawService_009C4840 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0;
	virtual void GetColor(uint32_t id, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // slot 31
	virtual void *GetEffect(uint32_t id) = 0;   // slot 32
};

cIGZDrawService_009C4840 *RZGetDrawService();   // 0x00913C72

#pragma warning(disable: 4716)

// ---- cGZWinSpinner_009C4840 (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C4840
{
	cFontColor_009C4840() : value(0xFF000000) {}
	uint32_t value;
};

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)

template <class T_009C4840>
class cRZAutoRefCountA_009C4840 : public cRZAutoRefCount<T_009C4840>
{
public:
	cRZAutoRefCountA_009C4840 &Assign(T_009C4840 *obj);   // 0x005447B0 (shared by all instances)
};

class cGZWinSpinner_009C4840 : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner_009C4840();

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
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);
	virtual ~cGZWinSpinner_009C4840();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType(int32_t type);
	virtual bool GetSpinnerType(int32_t &type) const;
	virtual bool SetSpinnerFlag(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag(int32_t flag) const;
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t &min, int32_t &max);
	virtual bool SetStepSize(int32_t value);
	virtual bool GetStepSize(int32_t &value);
	virtual bool SetImage(cIGZBuffer *image, const cRZRect &area);
	virtual bool SetButtonImage(cIGZBuffer *image);
	virtual bool GetButtonImage(cIGZBuffer *&image);
	virtual bool SetButtonImageArea(const cRZRect &area);
	virtual bool GetButtonImageArea(cRZRect &area);
	virtual bool SetFont(cIGZFont *newFont);
	virtual bool SetFontStyle(uint32_t style);
	virtual bool GetFontStyle(uint32_t &style);
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual bool SetFontColor(int32_t index, cRZColor color);
	virtual bool GetFontColor(int32_t index, uint32_t &color);
	virtual bool GetFontColor(int32_t index, cRZColor &color);
	virtual bool ClearFontColor(int32_t index);
	virtual bool SetTextAlignment(int32_t value);
	virtual bool GetTextAlignment(int32_t &value) const;
	virtual bool SetGutters(uint8_t x, uint8_t y);
	virtual bool GetGutters(uint8_t &x, uint8_t &y) const;
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d);
	virtual bool SetOutlineColor(int32_t index, const cRZColor &color);
	virtual bool GetOutlineColor(int32_t index, cRZColor &color);
	bool CalcMousePos(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue();   // 0x009C4B19
	void RequeryArea();           // 0x009C4BBC
	void CalcImageArea();         // 0x009C4D02
	void CaptureMouse();          // 0x0099BDFE
	void ReleaseMouse();          // 0x0099BE1E
	void PaintButtons(int32_t x); // 0x009C4E36

protected:
	uint32_t spinnerFlags;                    // +0xDC
	int32_t spinnerType;                      // +0xE0
	uint32_t unknownE4;
	cRZTimer timer;                         // +0xE8
	int32_t repeatDelay;                      // +0x100
	int32_t pressedButton;                    // +0x104
	int32_t hoverButton;                      // +0x108
	int32_t minValue;                         // +0x10C
	int32_t maxValue;                         // +0x110
	int32_t value;                            // +0x114
	int32_t stepSize;                         // +0x118
	cRZAutoRefCountA_009C4840<cIGZSpinnerFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C4840 fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C4840<cIGZSpinnerImage> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C4840 outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB_009C4840
{
public:
	virtual void U0() = 0;
	virtual void U1() = 0;
	virtual void U2() = 0;
	virtual void U3() = 0;
	virtual void U4() = 0;
	virtual void U5() = 0;
	virtual void U6() = 0;
	virtual void U7() = 0;
	virtual void U8() = 0;
	virtual void U9() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A_009C4840
{
public:
	virtual void S0() = 0;
	virtual void S1() = 0;
	virtual void S2() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5() = 0;
	virtual void S6() = 0;
	virtual void S7() = 0;
	virtual void S8() = 0;
	virtual void S9() = 0;
	virtual void S10() = 0;
	virtual void S11() = 0;
	virtual void S12() = 0;
	virtual void S13() = 0;
	virtual void S14() = 0;
	virtual void S15() = 0;
	virtual void S16() = 0;
	virtual void S17() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30() = 0;
	virtual void S31() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37() = 0;
	virtual cIObjB_009C4840 *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A_009C4840 *RZGetService913D7A();   // 0x00913D7A
void RZDrawBevelRect(cIGZWinDraw_009C4840 *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C4840")
bool cGZWinSpinner_009C4840::CalcMousePos(int32_t *pos, int32_t x, int32_t z)
{
    if (!IsPointInWindowWindowCoordinates(x, z))
    {
        *pos = 0;
        return false;
    }
    int32_t half = GetH() / 2;
    int32_t type = spinnerType;
    if (type == 0 || (type == 1 && x >= GetW() - unknown14C) || (type != 1 && x <= unknown14C))
        *pos = (z >= half) + 1;
    else
        *pos = 0;
    return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
