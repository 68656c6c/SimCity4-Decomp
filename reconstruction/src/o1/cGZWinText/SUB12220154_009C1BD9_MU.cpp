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

#include <string>
#pragma warning(disable: 4716)

// ---- cGZWinText_009C1BD9 (name from the Mac build symbols and the interface ID
// 0x212CDC1F = cIGZWinText_009C1BD9): a window that draws a caption in a font. Second
// base cIGZWinText_009C1BD9 at +0xD8. The interface methods are numbered by vtable slot
// (overloads would be regrouped by the compiler); names after the Mac build.

class cIGZFont_009C1BD9 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual uint32_t GetFontColor_009C1BD9() = 0;             // slot 12
	virtual uint32_t GetFontBackgroundColor_009C1BD9() = 0;   // slot 13
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void Unused23() = 0; virtual void Unused24() = 0; virtual void Unused25() = 0;
	virtual void Unused26() = 0; virtual void Unused27() = 0; virtual void Unused28() = 0;
	virtual void Unused29() = 0; virtual void Unused30() = 0; virtual void Unused31() = 0;
	virtual void Unused32() = 0; virtual void Unused33() = 0; virtual void Unused34() = 0;
	virtual void Unused35() = 0; virtual void Unused36() = 0;
	virtual int32_t CharHeight(void *buffer, uint32_t length) = 0;   // slot 37
	virtual void Unused38() = 0; virtual void Unused39() = 0; virtual void Unused40() = 0;
	virtual void Unused41() = 0; virtual void Unused42() = 0;
	virtual int32_t CalculateNumberOfLines(const char *buffer, uint32_t length, uint32_t width) = 0;   // slot 43
	virtual void Unused44() = 0; virtual void Unused45() = 0; virtual void Unused46() = 0;
	virtual void TextArea(const char *buffer, uint32_t length, cRZRect &area) = 0;   // slot 47
	virtual int32_t GetStringWidth(const char *buffer, uint32_t length) = 0;   // slot 48
	virtual void Unused49_009C1BD9() = 0; virtual void Unused50() = 0; virtual void Unused51_009C1BD9() = 0;
	virtual void DrawTextParagraph_009C1BD9(void *surface, const cRZRect *rect, const char *buffer, uint32_t length,
		uint32_t alignment, uint32_t color, uint32_t background, uint32_t a, uint32_t b) = 0;   // slot 52
};

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService_009C1BD9 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont_009C1BD9 *GetFont(uint32_t id) = 0;   // slot 5
};

cIGZFontService_009C1BD9 *RZGetFontService_009C1BD9();   // 0x00913C72 (the draw service)
void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360

template <class T>
class cRZAutoRefCountA_009C1BD9 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C1BD9 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

struct cFontColor_009C1BD9
{
	cFontColor_009C1BD9() : value(0xFF000000) {}
	uint32_t value;
};

class cIGZWinText_009C1BD9 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZString &SetCaption(cIGZString const &caption) = 0;
	virtual bool FitWindowToText_009C1BD9(bool a, bool b) = 0;
	virtual bool GetWinTextFlag_009C1BD9(uint32_t flag) = 0;
	virtual bool SetWinTextFlag_009C1BD9(uint32_t flag, bool value) = 0;
	virtual bool SetTextColorIdx_009C1BD9(int32_t index, uint32_t color) = 0;       // slot 8
	virtual bool SetTextColorRef_009C1BD9(int32_t index, uint32_t color) = 0;       // 9
	virtual bool SetTextColor0_009C1BD9(uint32_t color) = 0;                        // 10
	virtual bool GetTextColorIdx_009C1BD9(int32_t index, uint32_t *color) = 0;      // 11
	virtual bool GetTextColorRef_009C1BD9(int32_t index, uint32_t *color) = 0;      // 12
	virtual bool GetTextColor0_009C1BD9(uint32_t *color) = 0;                       // 13
	virtual bool ClearTextColorIdx_009C1BD9(int32_t index) = 0;                     // 14
	virtual bool ClearTextColor_009C1BD9() = 0;                                     // 15
	virtual bool SetBackgroundOpaque_009C1BD9(bool value) = 0;
	virtual bool IsBackgroundOpaque_009C1BD9() = 0;
	virtual bool SetFont_009C1BD9(cIGZFont_009C1BD9 *font) = 0;
	virtual bool SetFontStyle_009C1BD9(uint32_t style) = 0;
	virtual bool GetFontStyle_009C1BD9(uint32_t *style) = 0;
	virtual bool SetAlignment_009C1BD9(uint32_t alignment) = 0;
	virtual bool GetAlignment_009C1BD9(uint32_t *alignment) = 0;
	virtual bool SetGutters_009C1BD9(int8_t x, int8_t y) = 0;
	virtual bool GetGutters_009C1BD9(int8_t *x, int8_t *y) = 0;
	virtual bool SetTextOffsets_009C1BD9(int8_t x, int8_t y) = 0;
	virtual bool GetTextOffsets_009C1BD9(int8_t *x, int8_t *y) = 0;
	virtual void SetOutlineUse_009C1BD9(bool use, uint32_t color) = 0;
	virtual void GetOutlineUse_009C1BD9(bool *use, uint32_t *color) = 0;
};

class cGZWinText_009C1BD9 : public cGZWin, public cIGZWinText_009C1BD9
{
public:
	cGZWinText_009C1BD9();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual cIGZString &SetCaption(cIGZString const &text);
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual ~cGZWinText_009C1BD9();
	virtual cIGZWin *AsIGZWin();
	virtual bool FitWindowToText_009C1BD9(bool a, bool b);
	virtual bool GetWinTextFlag_009C1BD9(uint32_t flag);
	virtual bool SetWinTextFlag_009C1BD9(uint32_t flag, bool value);
	virtual bool SetTextColorIdx_009C1BD9(int32_t index, uint32_t color);
	virtual bool SetTextColorRef_009C1BD9(int32_t index, uint32_t color);
	virtual bool SetTextColor0_009C1BD9(uint32_t color);
	virtual bool GetTextColorIdx_009C1BD9(int32_t index, uint32_t *color);
	virtual bool GetTextColorRef_009C1BD9(int32_t index, uint32_t *color);
	virtual bool GetTextColor0_009C1BD9(uint32_t *color);
	virtual bool ClearTextColorIdx_009C1BD9(int32_t index);
	virtual bool ClearTextColor_009C1BD9();
	virtual bool SetBackgroundOpaque_009C1BD9(bool value);
	virtual bool IsBackgroundOpaque_009C1BD9();
	virtual bool SetFont_009C1BD9(cIGZFont_009C1BD9 *newFont);
	virtual bool SetFontStyle_009C1BD9(uint32_t style);
	virtual bool GetFontStyle_009C1BD9(uint32_t *style);
	virtual bool SetAlignment_009C1BD9(uint32_t newAlignment);
	virtual bool GetAlignment_009C1BD9(uint32_t *outAlignment);
	virtual bool SetGutters_009C1BD9(int8_t x, int8_t y);
	virtual bool GetGutters_009C1BD9(int8_t *x, int8_t *y);
	virtual bool SetTextOffsets_009C1BD9(int8_t x, int8_t y);
	virtual bool GetTextOffsets_009C1BD9(int8_t *x, int8_t *y);
	virtual void SetOutlineUse_009C1BD9(bool use, uint32_t color);
	virtual void GetOutlineUse_009C1BD9(bool *use, uint32_t *color);
	void GetMinTextArea(cRZRect &area, bool multiLine, bool bounded);   // 0x009C1BD9
	void CalcTextPos_009C1BD9();   // 0x009C1E6D

protected:
	const std::string &CaptionString_009C1BD9() const
	{
		return *reinterpret_cast<const std::string *>(reinterpret_cast<const char *>(&caption) + 4);
	}

	cRZAutoRefCountA_009C1BD9<cIGZFont_009C1BD9> font;   // +0xDC
	uint32_t fontStyle;                // +0xE0
	int8_t gutterX, gutterY;           // +0xE4
	int8_t offsetX, offsetY;           // +0xE6
	cRZRect textPos;                   // +0xE8
	uint32_t textFlags;                // +0xF8
	uint32_t outlineColor;             // +0xFC
	uint32_t unknown100;
	uint32_t alignment;                // +0x104
	cFontColor_009C1BD9 colors[2];              // +0x108 (0xDEADBEEF: unset)
	uint32_t horizontalAlign;          // +0x110
};

#pragma code_seg(".text$009C1BD9")
void cGZWinText_009C1BD9::GetMinTextArea(cRZRect &area, bool multiLine, bool bounded)
{
	if (font)
	{
		if (textFlags & 2)
		{
			if (multiLine)
			{
				if (bounded)
				{
										int32_t width = 1;
					uint32_t start = 0;
					uint32_t pos = CaptionString_009C1BD9().find('\n', 0);
					if (pos >= CaptionString_009C1BD9().size())
						width = font->GetStringWidth(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size());
					else
					{
						while (pos < CaptionString_009C1BD9().size())
						{
							{
								int32_t lineWidth = font->GetStringWidth(CaptionString_009C1BD9().data() + start, pos - start);
								if (width < lineWidth)
									width = lineWidth;
							}
							start = pos;
							pos = CaptionString_009C1BD9().find('\n', pos + 1);
							if (pos >= CaptionString_009C1BD9().size())
							{
								int32_t lineWidth = font->GetStringWidth(CaptionString_009C1BD9().data() + start, CaptionString_009C1BD9().size() - start);
								if (width < lineWidth)
									width = lineWidth;
							}
						}
					}
					int32_t height = font->CalculateNumberOfLines(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size(), width) * font->CharHeight(0, 0);
					area.Set(0, 0, width, height);
				}
				else
				{
					int32_t lineHeight = font->CharHeight(0, 0);
					int32_t maxWidth = lineHeight * 60;
					int32_t lines = font->CalculateNumberOfLines(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size(), maxWidth);
					int32_t height = lines * lineHeight;
					int32_t width = font->GetStringWidth(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size());
					if (lines <= 1)
						maxWidth = std::min(width, maxWidth);
					area.Set(0, 0, maxWidth, height);
				}
			}
			else
			{
				int32_t width = GetW() - gutterX * 2;
				if (width < 1)
					width = 1;
				int32_t height = font->CalculateNumberOfLines(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size(), width) * font->CharHeight(0, 0);
				area.Set(0, 0, width, height);
			}
		}
		else
			font->TextArea(CaptionString_009C1BD9().data(), CaptionString_009C1BD9().size(), area);
	}
	else
		area.Set(0, 0, 1, 1);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
