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

// ---- cGZWinSpinner_009C55F3 (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner_009C55F3): a number field with up/down buttons. Second
// base cIGZWinSpinner_009C55F3 at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C55F3
{
	cFontColor_009C55F3() : value(0xFF000000) {}
	uint32_t value;
};

class cIGZSpinnerImage_009C55F3 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual int32_t GetWidth() = 0;    // slot 9
	virtual int32_t GetHeight() = 0;   // slot 10
	virtual void GetRect_009C55F3(cRZRect *rect) = 0;   // slot 11
};

class cIGZSpinnerFont_009C55F3 : public cIGZUnknown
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
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual int32_t CharHeight(void *buffer, uint32_t length) = 0;   // slot 37
	virtual void Unused38() = 0; virtual void Unused39() = 0; virtual void Unused40() = 0;
	virtual void Unused41() = 0; virtual void Unused42() = 0; virtual void Unused43() = 0;
	virtual void Unused44() = 0; virtual void Unused45() = 0; virtual void Unused46() = 0;
	virtual void Unused47() = 0; virtual void Unused48_009C55F3() = 0; virtual void Unused49_009C55F3() = 0;
	virtual void Unused50() = 0; virtual void Unused51_009C55F3() = 0;
	virtual void DrawText(cIGZBuffer *buffer, const cRZRect *rect, const char *text, uint32_t length, uint32_t alignment, uint32_t color, uint32_t shadow, int32_t a, int32_t b) = 0;   // slot 52
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService_009C55F3 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZSpinnerFont_009C55F3 *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZSpinnerImage_009C55F3 *GetImage_009C55F3(uint32_t id, int32_t flag) = 0;   // slot 7
};

cIGZFontService_009C55F3 *RZGetFontService_009C55F3();   // 0x00913C72 (the draw service)

template <class T>
class cRZAutoRefCountA_009C55F3 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C55F3 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// (an unidentified helper object at +0xE8: it has a destructor and a start method)
struct cSpinTimer
{
	uint8_t data[0x18];
	cSpinTimer(int32_t n);   // 0x0088FEDF
	~cSpinTimer();   // 0x00A6D837
	void Start();    // 0x0089058F
	uint32_t GetElapsedTime();   // 0x00890198
};

class cIGZWinSpinner_009C55F3 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool SetSpinnerType_009C55F3(int32_t type) = 0;               // 4
	virtual bool GetSpinnerType_009C55F3(int32_t *type) = 0;
	virtual bool SetSpinnerFlag_009C55F3(int32_t flag, bool enabled) = 0;
	virtual bool GetSpinnerFlag_009C55F3(uint32_t flag) = 0;
	virtual int32_t GetValue() = 0;                              // 8
	virtual bool SetValue(int32_t value) = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetStepSize_009C55F3(int32_t value) = 0;
	virtual bool GetStepSize_009C55F3(int32_t *value) = 0;
	virtual bool SetImage_009C55F3(cIGZSpinnerImage_009C55F3 *image, const cRZRect *area) = 0;   // 14
	virtual bool SetButtonImage_009C55F3(cIGZSpinnerImage_009C55F3 *image) = 0;
	virtual bool GetButtonImage_009C55F3(cIGZSpinnerImage_009C55F3 **image) = 0;
	virtual bool SetButtonImageArea_009C55F3(const cRZRect *area) = 0;
	virtual bool GetButtonImageArea_009C55F3(cRZRect *area) = 0;
	virtual bool SetFont_009C55F3(cIGZSpinnerFont_009C55F3 *font) = 0;             // 19
	virtual bool SetFontStyle_009C55F3(uint32_t style) = 0;
	virtual bool GetFontStyle_009C55F3(uint32_t *style) = 0;
	virtual bool SetFontColorRaw_009C55F3(int32_t index, uint32_t color) = 0;    // 22
	virtual bool SetFontColorRef_009C55F3(int32_t index, uint32_t color) = 0;
	virtual bool GetFontColorRaw_009C55F3(int32_t index, uint32_t *color) = 0;
	virtual bool GetFontColorRef_009C55F3(int32_t index, uint32_t *color) = 0;
	virtual bool ClearFontColor_009C55F3(int32_t index) = 0;
	virtual bool SetTextAlignment_009C55F3(int32_t value) = 0;            // 27
	virtual bool GetTextAlignment_009C55F3(int32_t *value) = 0;
	virtual bool SetGutters_009C55F3(uint8_t x, uint8_t y) = 0;
	virtual bool GetGutters_009C55F3(uint8_t *x, uint8_t *y) = 0;
	virtual bool SetOutlineColors_009C55F3(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 31
	virtual bool GetOutlineColors_009C55F3(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d) = 0;
	virtual bool SetOutlineColor_009C55F3(int32_t index, const uint32_t *color) = 0;
	virtual bool GetOutlineColor_009C55F3(int32_t index, uint32_t *color) = 0;
};

class cGZWinSpinner_009C55F3 : public cGZWin, public cIGZWinSpinner_009C55F3
{
public:
	cGZWinSpinner_009C55F3();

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
	virtual ~cGZWinSpinner_009C55F3();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType_009C55F3(int32_t type);
	virtual bool GetSpinnerType_009C55F3(int32_t *type);
	virtual bool SetSpinnerFlag_009C55F3(int32_t flag, bool enabled);
	virtual bool GetSpinnerFlag_009C55F3(uint32_t flag);
	virtual int32_t GetValue();
	virtual bool SetValue(int32_t value);
	virtual bool SetMinMax(int32_t min, int32_t max);
	virtual bool GetMinMax(int32_t *min, int32_t *max);
	virtual bool SetStepSize_009C55F3(int32_t value);
	virtual bool GetStepSize_009C55F3(int32_t *value);
	virtual bool SetImage_009C55F3(cIGZSpinnerImage_009C55F3 *image, const cRZRect *area);
	virtual bool SetButtonImage_009C55F3(cIGZSpinnerImage_009C55F3 *image);
	virtual bool GetButtonImage_009C55F3(cIGZSpinnerImage_009C55F3 **image);
	virtual bool SetButtonImageArea_009C55F3(const cRZRect *area);
	virtual bool GetButtonImageArea_009C55F3(cRZRect *area);
	virtual bool SetFont_009C55F3(cIGZSpinnerFont_009C55F3 *newFont);
	virtual bool SetFontStyle_009C55F3(uint32_t style);
	virtual bool GetFontStyle_009C55F3(uint32_t *style);
	virtual bool SetFontColorRaw_009C55F3(int32_t index, uint32_t color);
	virtual bool SetFontColorRef_009C55F3(int32_t index, uint32_t color);
	virtual bool GetFontColorRaw_009C55F3(int32_t index, uint32_t *color);
	virtual bool GetFontColorRef_009C55F3(int32_t index, uint32_t *color);
	virtual bool ClearFontColor_009C55F3(int32_t index);
	virtual bool SetTextAlignment_009C55F3(int32_t value);
	virtual bool GetTextAlignment_009C55F3(int32_t *value);
	virtual bool SetGutters_009C55F3(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C55F3(uint8_t *x, uint8_t *y);
	virtual bool SetOutlineColors_009C55F3(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C55F3(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool SetOutlineColor_009C55F3(int32_t index, const uint32_t *color);
	virtual bool GetOutlineColor_009C55F3(int32_t index, uint32_t *color);
	bool CalcMousePos_009C55F3(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool SetCaptionFromValue_009C55F3();   // 0x009C4B19
	void RequeryArea_009C55F3();           // 0x009C4BBC
	void CalcImageArea_009C55F3();         // 0x009C4D02
	void PaintButtons_009C55F3(int32_t x); // 0x009C4E36
	void PaintButtonsImage_009C55F3(int32_t x); // 0x009C4ED7

protected:
	uint32_t spinnerFlags;                    // +0xDC
	int32_t spinnerType;                      // +0xE0
	uint32_t unknownE4;
	cSpinTimer timer;                         // +0xE8
	int32_t repeatDelay;                      // +0x100
	int32_t pressedButton;                    // +0x104
	int32_t hoverButton;                      // +0x108
	int32_t minValue;                         // +0x10C
	int32_t maxValue;                         // +0x110
	int32_t value;                            // +0x114
	int32_t stepSize;                         // +0x118
	cRZAutoRefCountA_009C55F3<cIGZSpinnerFont_009C55F3> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cFontColor_009C55F3 fontColors[3];                 // +0x128
	cRZAutoRefCountA_009C55F3<cIGZSpinnerImage_009C55F3> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	int16_t unknown148;
	int16_t unknown14A;
	int32_t unknown14C;
	int32_t unknown150;
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cFontColor_009C55F3 outlineColors[4];              // +0x158
	uint16_t unknown168;
	uint16_t unknown16A;
	uint32_t bevelColor;   // +0x16C
};

class cIObjB_009C55F3
{
public:
	virtual void U0_009C55F3() = 0;
	virtual void U1_009C55F3() = 0;
	virtual void U2_009C55F3() = 0;
	virtual void U3_009C55F3() = 0;
	virtual void U4_009C55F3() = 0;
	virtual void U5_009C55F3() = 0;
	virtual void U6_009C55F3() = 0;
	virtual void U7_009C55F3() = 0;
	virtual void U8_009C55F3() = 0;
	virtual void U9_009C55F3() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void FormatB_009C55F3(int64_t v, cIGZString *out, int32_t z) = 0;   // slot 16
	virtual void U17() = 0;
	virtual void FormatA_009C55F3(int64_t v, cIGZString *out) = 0;   // slot 18
};

class cIService913D7A_009C55F3
{
public:
	virtual void S0_009C55F3() = 0;
	virtual void S1_009C55F3() = 0;
	virtual void S2_009C55F3() = 0;
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5_009C55F3() = 0;
	virtual void S6_009C55F3() = 0;
	virtual void S7_009C55F3() = 0;
	virtual void S8() = 0;
	virtual void S9_009C55F3() = 0;
	virtual void S10_009C55F3() = 0;
	virtual void S11_009C55F3() = 0;
	virtual void S12() = 0;
	virtual void S13_009C55F3() = 0;
	virtual void S14_009C55F3() = 0;
	virtual void S15_009C55F3() = 0;
	virtual void S16() = 0;
	virtual void S17_009C55F3() = 0;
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
	virtual void S30_009C55F3() = 0;
	virtual void S31_009C55F3() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009C55F3() = 0;
	virtual cIObjB_009C55F3 *GetObj(int32_t n) = 0;   // slot 38
};

cIService913D7A_009C55F3 *RZGetService913D7A_009C55F3();   // 0x00913D7A
void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C55F3")
bool cGZWinSpinner_009C55F3::GZPaint()
{
	cRZRect text;
	cRZRect frame;
	int32_t buttonsX;
	bool drawText;
	bool drawFill;
	bool drawFrame;

	if (spinnerType == 1)
	{
		buttonsX = GetW() - unknown14C;
		frame.left = rect24.left;
		frame.top = rect24.top;
		frame.right = rect24.left - gutterX + buttonsX;
		frame.bottom = rect24.bottom;
		text.left = rect24.left + gutterX;
		text.top = (GetH() - lineHeight) / 2 + rect24.top;
		text.right = frame.right - gutterX;
		text.bottom = text.top + lineHeight;
		drawText = font != 0;
		drawFrame = (spinnerFlags & 1) != 0;
		drawFill = (spinnerFlags & 2) != 0;
	}
	else
	{
		buttonsX = 0;
		if (spinnerType == 2)
		{
			frame.left = unknown14C + rect24.left + gutterX;
			frame.top = rect24.top;
			frame.right = rect24.right;
			frame.bottom = rect24.bottom;
			text.left = frame.left + gutterX;
			text.top = (GetH() - lineHeight) / 2 + rect24.top;
			text.right = rect24.right - gutterX;
			text.bottom = text.top + lineHeight;
			drawText = font != 0;
			drawFrame = (spinnerFlags & 1) != 0;
			drawFill = (spinnerFlags & 2) != 0;
		}
		else
		{
			drawText = false;
			drawFrame = false;
			drawFill = false;
		}
	}

	if (drawFrame)
	{
		cRZRect line(frame.left, frame.top, frame.right - 1, frame.bottom - 1);
		member6C->SetColor(outlineColors[0].value);
		member6C->Line(line.left, line.top, line.left, line.bottom);
		member6C->SetColor(outlineColors[1].value);
		member6C->Line(line.left, line.top, line.right, line.top);
		member6C->SetColor(outlineColors[2].value);
		member6C->Line(line.right, line.top, line.right, line.bottom);
		member6C->SetColor(outlineColors[3].value);
		member6C->Line(line.left, line.bottom, line.right, line.bottom);
		frame.Inset(1, 1);
	}
	if (drawFill)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(frame);
	}
	if (buttonImage == 0)
		PaintButtons_009C55F3(buttonsX);
	else
		PaintButtonsImage_009C55F3(buttonsX);

	if (drawText)
	{
		uint32_t color;
		if (GetFlag(2))
		{
			if (hoverButton == 0)
				color = fontColors[0].value;
			else
				color = fontColors[1].value;
		}
		else
			color = fontColors[2].value;
		if (color == 0xDEADBEEF)
		{
			if (font)
				font->DrawText(member68, &text, caption.c_str(), caption.size(), textAlignment, 0x8000000, 0x8000000, 0, 0);
		}
		else
		{
			if (font)
				font->DrawText(member68, &text, caption.c_str(), caption.size(), textAlignment, ConvertPackedRGBToNative(color), 0x8000000, 0, 0);
		}
	}

	int32_t dir;
	if (pressedButton == 2 && hoverButton == 2)
		dir = -1;
	else if (pressedButton == 1 && hoverButton == 1)
		dir = 1;
	else
		return true;
	if (timer.GetElapsedTime() > (uint32_t)repeatDelay && dir != 0)
	{
		if (dir > 0)
			static_cast<cIGZWinSpinner_009C55F3 *>(this)->SetValue(value + stepSize);
		else
			static_cast<cIGZWinSpinner_009C55F3 *>(this)->SetValue(value - stepSize);
		if ((uint32_t)repeatDelay > 50)
			repeatDelay -= 50;
		timer.Start();
	}
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
