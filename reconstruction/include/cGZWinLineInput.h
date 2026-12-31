#ifndef SC4_CGZWINLINEINPUT_H
#define SC4_CGZWINLINEINPUT_H
// cGZWinLineInput: a single-line text field (registry name; class 0x21335C5A). cGZWin is the first base, the interface cIGZWinLineInput the second at +0xD8; own members from +0xDC.
// Names of the methods that are not virtual: the Mac editions (names/mac64_pairs.tsv), where they have one. Those of the members are ours.
#include <stdlib.h>
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cIGZWinLineInput.h"

class cGZWinLineInput : public cGZWin, public cIGZWinLineInput
{
public:
	cGZWinLineInput(bool flag);   // 0x009C68AC
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C59B6
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();   // 0x009C59E3
	virtual bool Shutdown();   // 0x009C5B35
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009C5F96
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009C64B7
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);   // 0x009C5DD5
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);   // 0x009C5DEF
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009C636A
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009C641D
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009C6447
	virtual ~cGZWinLineInput();   // 0x009C69B5
	virtual cIGZWin *AsIGZWin();
	virtual bool SetFont(cIGZFont *font);   // 0x009C5BBA
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009C5C11
	virtual bool SetFontColor(uint32_t color);   // 0x009C5C01
	virtual bool GetFontColor(int32_t index, uint32_t *color);   // 0x009C5C48
	virtual bool ClearFontColor(int32_t index);   // 0x009C5C6B
	virtual bool SetFilled(bool value);   // 0x009C5C7C
	virtual bool IsFilled();   // 0x009C5C96
	virtual bool SetOutlineType(int32_t type);   // 0x009C5CBD
	virtual bool GetOutlineType(int32_t *type);
	virtual bool SetOutlineColor(uint32_t color);   // 0x009C5CAF
	virtual bool SetOutlineColor(int32_t index, uint32_t color);   // 0x009C5CC9
	virtual bool GetOutlineColor(int32_t index, uint32_t *color);   // 0x009C5D0E
	virtual bool SetOutline(bool value);   // 0x009C5C9A
	virtual bool SetHighlightFillColor(uint32_t color);   // 0x009C5D3C
	virtual bool GetHighlightFillColor(uint32_t *color);   // 0x009C5D68
	virtual bool SetHighlightFillAlpha(float alpha);   // 0x009C5D86
	virtual bool GetHighlightFillAlpha(float *alpha);   // 0x009C5DC7
	virtual int32_t GetText(cIGZString *out);   // 0x009C62EB
	virtual bool SetText(const char *text);   // 0x009C6A7E
	virtual bool SetTextString(cIGZString *text);   // 0x009C701E
	virtual bool SetTextString2(cIGZString *text);   // 0x009C5DFC
	virtual bool SetCursorLoc(uint32_t pos);   // 0x009C62C9
	virtual bool GetCursorLoc(uint32_t *pos);
	virtual bool IsEditable();   // 0x009C5E01
	virtual bool SetEditable(bool value);   // 0x009C5E05
	virtual bool SetCharacterLimit(int32_t limit);   // 0x009C5E50
	virtual bool GetCharacterLimit(int32_t *limit);   // 0x009C5E5C
	virtual bool SetSelection(uint32_t start, uint32_t length);   // 0x009C6305
	virtual bool GetSelection(uint32_t *start, uint32_t *length);   // 0x009C5E6A
	virtual bool SetGutters(uint8_t a, uint8_t b, uint8_t c, uint8_t d);   // 0x009C5E84
	virtual bool GetGutters(uint8_t *a, uint8_t *b, uint8_t *c, uint8_t *d);   // 0x009C5EB3
	virtual bool GetMinMaxInfo(cRZRect *out);   // 0x009C5EDC
	virtual bool SetSoundID(int32_t index, uint32_t soundID);   // 0x009C5F34
	virtual bool PlaySoundA(int32_t index);   // 0x009C6096

	uint32_t LenWithoutSelection()
	{
		uint32_t n = text.size();
		if (selStart != selEnd)
			n -= abs(selEnd - selStart);
		return n;
	}
	void paint_outline();                     // 0x009C5FEB
	bool UpdateViewLocation();                       // 0x009C61D1
	int32_t FindTextIndexFromCursorLocation(int32_t x);               // 0x009C610B
	bool DeleteChar(uint32_t pos, uint32_t n); // 0x009C647A
	void draw_text(int32_t x, int32_t y, uint32_t pos, uint32_t n, uint32_t flags);   // 0x009C69E0
	bool InsertChar(int32_t ch, uint32_t pos); // 0x009C6F14
	void send_line_input_completed_msg();      // 0x009C5F4E
	void send_line_input_changed_msg();     // 0x009C5F72

protected:
	int32_t encoding;                          // +0xDC
	uint32_t caret;                            // +0xE0
	int32_t selStart;                          // +0xE4
	int32_t selEnd;                            // +0xE8
	uint32_t scroll;                           // +0xEC
	cRZString text;                             // +0xF0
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
	int8_t gutters[4];                        // +0x140: left, top, right, bottom (0x009C61D1)
	uint32_t soundIDs[3];                      // +0x144
};

#endif
