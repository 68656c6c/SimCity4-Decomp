#ifndef SC4_CGZWINTEXT_H
#define SC4_CGZWINTEXT_H
// cGZWinText: a window with a text (Mac build symbols). cGZWin is the first base, the interface cIGZWinText the second at +0xD8; own members from +0xDC.
// Names of the methods that are not virtual: the Mac editions (names/mac64_pairs.tsv), where they have one. Those of the members are ours.
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cIGZWinText.h"
#include "cRZColor.h"

class cGZWinText : public cGZWin, public cIGZWinText
{
public:
	cGZWinText();   // 0x009C19C8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C160F
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009C163C
	virtual bool Init();   // 0x009C17DF
	virtual bool Shutdown();   // 0x009C183F
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009C20D3
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x009C20B2
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);   // 0x009C16A9
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual ~cGZWinText();   // 0x009C1A6B
	virtual cIGZWin *AsIGZWin();
	virtual bool FitWindowToText(bool a, bool b);   // 0x009C1E18
	virtual bool GetWinTextFlag(int32_t flag);
	virtual bool SetWinTextFlag(int32_t flag, bool value);   // 0x009C1F89
	virtual bool SetTextColor(int32_t index, cRZColor color);
	virtual bool SetTextColor(int32_t index, uint32_t color);   // 0x009C1864
	virtual bool SetTextColor(uint32_t color);   // 0x009C16C3
	virtual bool GetTextColor(int32_t index, cRZColor &color);   // 0x009C1967
	virtual bool GetTextColor(int32_t index, uint32_t &color);   // 0x009C1931
	virtual bool GetTextColor(uint32_t &color);   // 0x009C16D1
	virtual bool ClearTextColor(uint32_t index);   // 0x009C198E
	virtual bool ClearTextColor();   // 0x009C16DF
	virtual bool SetBackgroundOpaque(bool value);   // 0x009C16E7
	virtual bool IsBackgroundOpaque();   // 0x009C16F5
	virtual bool SetFont(cIGZFont *newFont);   // 0x009C200E
	virtual bool SetFontStyle(uint32_t style);   // 0x009C16FD
	virtual bool GetFontStyle(uint32_t &style);   // 0x009C1745
	virtual bool SetAlignment(uint32_t newAlignment);
	virtual bool GetAlignment(uint32_t &outAlignment);   // 0x009C17D1
	virtual bool SetGutters(int8_t x, int8_t y);   // 0x009C2094
	virtual bool GetGutters(int8_t &x, int8_t &y);   // 0x009C175B
	virtual bool SetTextOffsets(int8_t x, int8_t y);   // 0x009C1772
	virtual bool GetTextOffsets(int8_t &x, int8_t &y);   // 0x009C1785
	virtual void SetOutlineUse(bool use, uint32_t color);   // 0x009C179C
	virtual void GetOutlineUse(bool &use, uint32_t &color);   // 0x009C17B7
	void get_min_text_area(cRZRect &area, bool multiLine, bool bounded);   // 0x009C1BD9
	void calc_text_pos();   // 0x009C1E6D

protected:
	const std::string &CaptionString() const
	{
		return *reinterpret_cast<const std::string *>(reinterpret_cast<const char *>(&caption) + 4);
	}

	cRZAutoRefCount<cIGZFont> font;   // +0xDC
	uint32_t fontStyle;                // +0xE0
	int8_t gutterX, gutterY;           // +0xE4
	int8_t offsetX, offsetY;           // +0xE6
	cRZRect textPos;                   // +0xE8
	uint32_t textFlags;                // +0xF8: 2 several lines, 4 filled background, 8 outline, 0x10000000 colors not used (0x007BE7A0)
	uint32_t outlineColor;             // +0xFC
	uint32_t unknown100;
	uint32_t alignment;                // +0x104
	cRZColor colors[2];              // +0x108 (0xDEADBEEF: unset)
	uint32_t horizontalAlign;          // +0x110
};

#endif
