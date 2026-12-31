#ifndef SC4_CGZWINCOMBO_H
#define SC4_CGZWINCOMBO_H
// cGZWinCombo (Mac name; constructor 0x009CF772): a combo box. cGZWin is the first base (vtable 0x00AE2970, own virtual functions from slot 151),
// the interface cIGZWinCombo (0x412CE496) the second at +0xD8 (vtable 0x00AE2BE8, 42 slots). A text edit child (id 0x53430D98) shows the selection;
// the arrow button is drawn by the combo itself. Names of the own virtual functions: the Mac build. Those of the members are ours.
#include <list>
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinCombo.h"
#include "cIGZWinTextEdit.h"
#include "cRZString.h"

class cGZWinCombo : public cGZWin, public cIGZWinCombo
{
public:
	cGZWinCombo(bool editable);   // 0x009CF772
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009CE74A
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CED9F
	virtual bool Init();   // 0x009CE7B3
	virtual bool Shutdown();   // 0x009CE936
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009CF097
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009CE9C0
	virtual bool GZPaint();   // 0x009CF241
	virtual void SetFillColor(uint32_t color);   // 0x009CEA4B
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009CED39
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009CED2C
	virtual ~cGZWinCombo();   // 0x009CF880
	virtual cIGZWinTextEdit *get_text_edit();   // slot 151; 0x009CEE5E
	virtual bool create_text_edit();   // 0x009CEE91
	virtual bool get_string_address_from_index(int32_t index, const cRZString *&text) const;   // 0x009CF38C
	virtual bool layout(int32_t width, int32_t height);   // 0x009CEFF6
	virtual bool do_drop_down();   // 0x009CF3C8
	virtual bool send_combo_changed_msg();   // slot 156; 0x009CF071

	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZWinTextEdit *GetLineInput();   // 0x0092EC14
	virtual cIGZWinTextEdit *GetTextEdit();   // 0x009CE781
	virtual void SetFlag(int32_t flag);   // 0x009CE973
	virtual void SetFlags(int32_t newFlags);   // 0x009CE9A5
	virtual void ClearFlag(int32_t flag);   // 0x009CE98B
	virtual bool IsFlagSet(int32_t flag);   // 0x00999055
	virtual int32_t GetFlags();   // 0x009D7E63
	virtual void SetFont(cIGZFont *newFont);   // 0x009CEC0B
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009CEAA2
	virtual uint32_t GetFontColor(int32_t index) const;   // 0x009CEB0B
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;   // 0x009CEB16
	virtual void ClearFontColor(int32_t index);   // 0x009CEB34
	virtual bool SetHighlightColor(uint32_t color);   // 0x009CEC8A
	virtual bool GetHighlightColor(uint32_t &color) const;   // 0x009CECB8
	virtual bool SetHighlightFillAlpha(float alpha);   // 0x009CECD1
	virtual bool GetHighlightFillAlpha(float &alpha) const;   // 0x009CED04
	virtual bool GetEditable() const;   // 0x009CEC4A
	virtual bool SetEditable(bool value);   // 0x009CEC4E
	virtual bool SetDropDownOutlineColor(uint32_t color);   // 0x009CED12
	virtual bool GetDropDownOutlineColor(uint32_t &color) const;   // 0x009CED1E
	virtual bool RemoveString(const cIGZString &text);   // 0x009CEE2C
	virtual bool RemoveString(int32_t index);   // 0x009CF6EC
	virtual void RemoveAllStrings();   // 0x009CF742
	virtual bool InsertString(const cIGZString &text, int32_t index);   // 0x009CF975
	virtual bool SetSelection(int32_t index, bool sendChangedNotification);   // 0x009CF8C7
	virtual int32_t GetSelection() const;
	virtual bool GetSelection(int32_t &index, cIGZString &text) const;   // 0x009CEDE5
	virtual bool GetStringFromIndex(int32_t index, cIGZString &text) const;   // 0x009CEDFF
	virtual bool GetIndexFromString(int32_t &index, const cIGZString &text) const;   // 0x009CF343
	virtual bool SetComboDownArrow(cIGZBuffer *image, const cRZRect *area);   // 0x009CF122
	virtual bool GetComboDownArrow(cIGZBuffer *&image, cRZRect &area) const;   // 0x009CF1FB
	virtual bool SetComboDownColor(uint32_t color);   // 0x009CEA7A
	virtual bool GetComboDownColor(uint32_t &color) const;   // 0x009CEA94
	virtual bool SetBtnGutter(int8_t value);   // 0x009CEB45
	virtual bool GetBtnGutter(int8_t &value) const;   // 0x009CEB79
	virtual bool SetTextGutters(int8_t x, int8_t y);   // 0x009CEB87
	virtual bool GetTextGutters(int8_t &x, int8_t &y) const;   // 0x009CEBF4
	virtual bool GetMinMaxInfo(cRZRect &info);   // 0x009CF2DD: left, top the least width and height, right, bottom the greatest

protected:
	int32_t flags;                 // +0xDC
	std::list<cRZString> strings;  // +0xE0
	int32_t selection;             // +0xE4
	bool locked;                   // +0xE8
	int32_t stringCount;           // +0xEC
	cIGZFont *font;                // +0xF0
	uint32_t fontColors[3];        // +0xF4
	uint32_t highlightColor;       // +0x100
	float highlightAlpha;          // +0x104
	uint32_t outlineColor;         // +0x108
	bool editable;                 // +0x10C
	cIGZBuffer *arrowImage;        // +0x110
	int32_t imgLeft;               // +0x114
	int32_t imgTop;                // +0x118
	int32_t frameW;                // +0x11C
	int32_t frameH;                // +0x120
	int32_t arrowX;                // +0x124
	int32_t arrowY;                // +0x128
	int32_t frameX;                // +0x12C
	uint32_t arrowColor;           // +0x130
	int8_t btnWidth;               // +0x134
	int8_t textGutterX;            // +0x135
	int8_t textGutterY;            // +0x136
	bool dirty;                    // +0x137
	int32_t textWidth;             // +0x138, of the longest string
};

#endif
