// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZVariant.h"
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
#include "cGZWinListBox.h"
#include "cGZWinF2.h"
#include "cIGZWinLineInput.h"

// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).

// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.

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

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

template <class T>
class cRZAutoRefCountA_009C69E0 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C69E0 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput_009C69E0 (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line

cIGZLineInputService *RZGetLineInputService();   // 0x00913C72
int32_t RZGetEncoding();   // 0x00940DA8

class cIGZLineText_009C69E0 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void CopyFrom_009C69E0(cIGZUnknown *text) = 0;   // slot 14
};

class cIGZLineSvc_009C69E0 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual bool Play_009C69E0(cIGZUnknown *obj);   // slot 8
	virtual void U09(); virtual void U10(); virtual void U11(); virtual void U12();
	virtual bool Find(uint32_t type, uint32_t iid, cIGZUnknown **out, void *obj, uint32_t a, uint32_t b, uint32_t c);   // slot 13
};
cIGZLineSvc_009C69E0 *RZGetLineSvc_009C69E0();   // 0x00913C9E

// (the string at +0xF4: an STLport string)
struct cLIStr_009C69E0
{
	void erase(uint32_t pos, uint32_t n);        // 0x004425C0
	void resize(uint32_t n, char c);             // 0x00442E90
};

struct cTmpStr_009C69E0
{
	cTmpStr_009C69E0(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr_009C69E0() { vp = (void *)0xA80810; }
};

int __cdecl Fn009106A9_009C69E0(const char *text, uint32_t length, int encoding);   // 0x009106A9

void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360
void RZDrawBevel(cIGZDrawContext *draw, const cRZRect *rect, uint32_t colorA, uint32_t colorB);   // 0x008D9470

int __cdecl Fn0091073C_009C69E0(const char *text, uint32_t length, int encoding);   // 0x0091073C

struct cLineTextView_009C69E0 { void *vp; char *begin; char *end; };

class cGZWinLineInput_009C69E0 : public cGZWin, public cIGZWinLineInput
{
public:
	cGZWinLineInput_009C69E0(bool flag);   // 0x009C68AC
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinLineInput_009C69E0();
	virtual cIGZWin *AsIGZWin();
	virtual bool SetFont(cIGZFont *font);
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual bool SetFontColor(uint32_t color);
	virtual bool GetFontColor(int32_t index, uint32_t *color);
	virtual bool ClearFontColor(int32_t index);
	virtual bool SetFilled(bool value);
	virtual bool IsFilled();
	virtual bool SetOutlineType(int32_t type);
	virtual bool GetOutlineType(int32_t *type);
	virtual bool SetOutlineColor(uint32_t color);
	virtual bool SetOutlineColor(int32_t index, uint32_t color);
	virtual bool GetOutlineColor(int32_t index, uint32_t *color);
	virtual bool SetOutline(bool value);
	virtual bool SetHighlightFillColor(uint32_t color);
	virtual bool GetHighlightFillColor(uint32_t *color);
	virtual bool SetHighlightFillAlpha(float alpha);
	virtual bool GetHighlightFillAlpha(float *alpha);
	virtual int32_t GetText(cIGZString *out);
	virtual bool SetText(const char *text);
	virtual bool SetTextString(cIGZString *text);
	virtual bool SetTextString2(cIGZString *text);
	virtual bool SetCursorLoc(uint32_t pos);
	virtual bool GetCursorLoc(uint32_t *pos);
	virtual bool IsEditable();
	virtual bool SetEditable(bool value);
	virtual bool SetCharacterLimit(int32_t limit);
	virtual bool GetCharacterLimit(int32_t *limit);
	virtual bool SetSelection(uint32_t start, uint32_t length);
	virtual bool GetSelection(uint32_t *start, uint32_t *length);
	virtual bool SetGutters(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
	virtual bool GetGutters(uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d);
	virtual bool GetMinMaxInfo(cRZRect *out);
	virtual bool SetSoundID(int32_t index, void *image);
	virtual bool Slot37(int32_t index);
	cIGZWin *Fn99BDF3();      // 0x0099BDF3
	void SetFillColorNativeCall(uint32_t color);   // 0x0099BF1F

	uint32_t LenWithoutSelection_009C69E0()
	{
		uint32_t n = text.size();
		if (selStart != selEnd)
			n -= abs(selEnd - selStart);
		return n;
	}
	void DrawBackground_009C69E0();                     // 0x009C5FEB
	bool UpdateScroll_009C69E0();                       // 0x009C61D1
	int32_t PosFromX_009C69E0(int32_t x);               // 0x009C610B
	bool EraseRange_009C69E0(uint32_t pos, uint32_t n); // 0x009C647A
	void DrawSegment(int32_t x, int32_t y, uint32_t pos, uint32_t n, uint32_t flags);   // 0x009C69E0
	bool InsertChar_009C69E0(int32_t ch, uint32_t pos); // 0x009C6F14
	void NotifyChanged_009C69E0();      // 0x009C5F4E
	void NotifyChanged2_009C69E0();     // 0x009C5F72

protected:
	int32_t encoding;                          // +0xDC
	uint32_t caret;                            // +0xE0
	int32_t selStart;                          // +0xE4
	int32_t selEnd;                            // +0xE8
	uint32_t scroll;                           // +0xEC
	cLIText text;                              // +0xF0
	uint8_t flag104;                           // +0x104
	uint8_t pad105[3];
	cIGZFont *font;                        // +0x108
	int32_t fontHeight;                        // +0x10C
	uint32_t fontColors[3];                    // +0x110
	int32_t backgroundType;                    // +0x11C
	uint32_t colors[4];                        // +0x120
	uint32_t caretColor;                       // +0x130
	float alpha;                               // +0x134
	bool flag138;                              // +0x138
	bool flag139;                              // +0x139
	uint8_t pad13A[2];
	int32_t limit;                             // +0x13C
	int8_t gutters[4];                        // +0x140
	void *images[3];                           // +0x144
};

#pragma code_seg(".text$009C69E0")
void cGZWinLineInput_009C69E0::DrawSegment(int32_t x, int32_t y, uint32_t pos, uint32_t n, uint32_t colorIndex)
{
	uint32_t color = fontColors[colorIndex];
	if (color != 0xDEADBEEF)
	{
		cRZString tmp_009C69E0(text.data() + pos, n);
		font->DrawTextLine(member68, x, y, tmp_009C69E0.data(), tmp_009C69E0.size(), color, 0x8000000, 0, 0);
	}
	else
		font->DrawTextLine(member68, x, y, text.data() + pos, n, 0x8000000, 0x8000000, 0, 0);
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
