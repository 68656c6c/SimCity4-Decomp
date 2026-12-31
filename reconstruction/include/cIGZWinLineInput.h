#ifndef SC4_CIGZWINLINEINPUT_H
#define SC4_CIGZWINLINEINPUT_H

#include "gzcom.h"

class cIGZFont;
class cIGZString;
class cIGZWin;
struct cRZRect;

// The interface of cGZWinLineInput, vtable 0x00AE0F18. Names: its functions in work/gx/classtables. cl puts all overloads of a name where the first one
// stands, the last one declared first.
class cIGZWinLineInput : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 4
	virtual bool SetFontColor(uint32_t color) = 0;   // slot 6
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;   // slot 5
	virtual bool GetFontColor(int32_t index, uint32_t *color) = 0;
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual bool SetFilled(bool value) = 0;   // slot 9
	virtual bool IsFilled() = 0;
	virtual bool SetOutlineType(int32_t type) = 0;   // slot 11
	virtual bool GetOutlineType(int32_t *type) = 0;
	virtual bool SetOutlineColor(int32_t index, uint32_t color) = 0;   // slot 14
	virtual bool SetOutlineColor(uint32_t color) = 0;   // slot 13
	virtual bool GetOutlineColor(int32_t index, uint32_t *color) = 0;
	virtual bool SetOutline(bool value) = 0;   // slot 16
	virtual bool SetHighlightFillColor(uint32_t color) = 0;
	virtual bool GetHighlightFillColor(uint32_t *color) = 0;
	virtual bool SetHighlightFillAlpha(float alpha) = 0;   // slot 19
	virtual bool GetHighlightFillAlpha(float *alpha) = 0;
	virtual int32_t GetText(cIGZString *out) = 0;   // slot 21
	virtual bool SetText(const char *text) = 0;
	virtual bool SetTextString(cIGZString *text) = 0;   // slot 23
	virtual bool SetTextString2(cIGZString *text) = 0;   // slot 24
	virtual bool SetCursorLoc(uint32_t pos) = 0;   // slot 25
	virtual bool GetCursorLoc(uint32_t *pos) = 0;   // slot 26
	virtual bool IsEditable() = 0;   // slot 27
	virtual bool SetEditable(bool value) = 0;
	virtual bool SetCharacterLimit(int32_t limit) = 0;   // slot 29
	virtual bool GetCharacterLimit(int32_t *limit) = 0;
	virtual bool SetSelection(uint32_t start, uint32_t length) = 0;   // slot 31
	virtual bool GetSelection(uint32_t *start, uint32_t *length) = 0;
	virtual bool SetGutters(uint8_t a, uint8_t b, uint8_t c, uint8_t d) = 0;   // slot 33
	virtual bool GetGutters(uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d) = 0;
	virtual bool GetMinMaxInfo(cRZRect *out) = 0;   // slot 35
	virtual bool SetSoundID(int32_t index, uint32_t soundID) = 0;   // slot 36
	virtual bool PlaySoundA(int32_t index) = 0;   // slot 37, 0x009C6096; PlaySound after a macro of windows.h
};

#endif
