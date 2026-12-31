#ifndef SC4_CGZWINCOMBO_H
#define SC4_CGZWINCOMBO_H
// cGZWinCombo: the framework's combo box (class ID 0x0000059B, constructor 0x009CF772, 0x13C bytes), over the interface cIGZWinCombo
// (IID 0x412CE496). A text field (cGZWinTextEdit, child window kTextEditID) shows the selection, the combo box draws the arrow button
// itself, and do_drop_down shows the strings in a list box (cGZWinListBox, window ID kListBoxID).
// cGZWin is the first base (vtable 0x00AE2970, 157 slots, the first 151 from cGZWin), the interface the second at +0xD8 (vtable 0x00AE2BE8).
// Layout: the constructor sets every member, and the interface has a getter or setter for most of them; the program allocates
// 0x13C bytes for one (0x00998A24).
// Slots: names and argument types come from the Mac build (work/gx/classtables, names/mac64_pairs.tsv), and every method pops the bytes of
// the arguments declared here. Names of parameters, members and constants are ours.
#include <stddef.h>
#include <list>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZWinCombo.h"
#include "cRZString.h"

class cIGZBuffer;
class cIGZFont;
class cIGZWinTextEdit;

class cGZWinCombo : public cGZWin, public cIGZWinCombo
{
public:
	enum
	{
		kTextEditID = 0x53430D98,   // window ID of the text field
		kListBoxID = 0x53430D99     // window ID of the list box
	};

	enum
	{
		kFlagFitWidth = 0x1   // the list box grows to fit the longest string, up to the main window's width less 16 (0x009CF3C8)
	};

	// SetFontColor passes them on to the text field as kColorText, kColorDisabled and kColorHighlighted.
	enum FontColorIndex
	{
		kFontColorNormal = 0,
		kFontColorDisabled = 1,
		kFontColorHighlighted = 2,
		kFontColorCount = 3
	};

	enum
	{
		kColorNotSet = 0xDEADBEEF   // Init replaces it with a color of the window control manager, except for kFontColorNormal
	};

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
	virtual void SetFillColor(uint32_t nativeColor);   // 0x009CEA4B
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009CED39
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009CED2C
	virtual ~cGZWinCombo();   // 0x009CF880

	virtual cIGZWinTextEdit *get_text_edit();   // slot 151, 0x009CEE5E
	virtual bool create_text_edit();   // 0x009CEE91
	virtual bool get_string_address_from_index(int32_t index, const cRZString *&text) const;   // 0x009CF38C
	virtual bool layout(int32_t width, int32_t height);   // 0x009CEFF6
	virtual bool do_drop_down();   // 0x009CF3C8
	virtual bool send_combo_changed_msg();   // slot 156, 0x009CF071

	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZWinTextEdit *GetLineInput();   // 0x0092EC14
	virtual cIGZWinTextEdit *GetTextEdit();   // 0x009CE781: creates the text field if there is none
	virtual void SetFlag(int32_t mask);   // 0x009CE973
	virtual void SetFlags(int32_t newFlags);   // 0x009CE9A5
	virtual void ClearFlag(int32_t mask);   // 0x009CE98B
	virtual bool IsFlagSet(int32_t mask);   // 0x00999055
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
	virtual bool InsertString(const cIGZString &text, int32_t index);   // 0x009CF975: 0 is the front, -2 or past the end the back
	virtual bool SetSelection(int32_t index, bool sendChangedNotification);   // 0x009CF8C7
	virtual int32_t GetSelection() const;   // 0x009CEDE1
	virtual bool GetSelection(int32_t &index, cIGZString &text) const;   // 0x009CEDE5
	virtual bool GetStringFromIndex(int32_t index, cIGZString &text) const;   // 0x009CEDFF
	virtual bool GetIndexFromString(int32_t &index, const cIGZString &text) const;   // 0x009CF343
	virtual bool SetComboDownArrow(cIGZBuffer *image, const cRZRect *imageArea);   // 0x009CF122: four pictures side by side
	virtual bool GetComboDownArrow(cIGZBuffer *&image, cRZRect &imageArea) const;   // 0x009CF1FB
	virtual bool SetComboDownColor(uint32_t color);   // 0x009CEA7A
	virtual bool GetComboDownColor(uint32_t &color) const;   // 0x009CEA94
	virtual bool SetBtnGutter(int8_t width);   // 0x009CEB45
	virtual bool GetBtnGutter(int8_t &width) const;   // 0x009CEB79
	virtual bool SetTextGutters(int8_t x, int8_t y);   // 0x009CEB87
	virtual bool GetTextGutters(int8_t &x, int8_t &y) const;   // 0x009CEBF4
	virtual bool GetMinMaxInfo(cRZRect &info);   // 0x009CF2DD: left and top are the least width and height, right and bottom the greatest

protected:
	uint32_t comboFlags;                  // +0xDC
	std::list<cRZString> strings;         // +0xE0
	int32_t selection;                    // +0xE4, -1: none
	bool droppedDown;                     // +0xE8, the list box is open
	int32_t stringCount;                  // +0xEC
	cIGZFont *font;                       // +0xF0
	uint32_t fontColors[kFontColorCount]; // +0xF4
	uint32_t highlightColor;              // +0x100
	float highlightFillAlpha;             // +0x104
	uint32_t dropDownOutlineColor;        // +0x108
	bool editable;                        // +0x10C
	cIGZBuffer *arrowImage;               // +0x110
	int32_t arrowImageLeft;               // +0x114, the first of the four pictures: disabled, normal, dropped down and one not used
	int32_t arrowImageTop;                // +0x118
	int32_t arrowWidth;                   // +0x11C
	int32_t arrowHeight;                  // +0x120
	int32_t arrowX;                       // +0x124
	int32_t arrowY;                       // +0x128
	int32_t arrowFrameX;                  // +0x12C, left side of the picture that GZPaint shows
	uint32_t comboDownColor;              // +0x130, the arrow button without an image
	int8_t btnGutter;                     // +0x134
	int8_t textGutterX;                   // +0x135
	int8_t textGutterY;                   // +0x136
	bool stringWidthDirty;                // +0x137
	int32_t maxStringWidth;               // +0x138, do_drop_down computes it when stringWidthDirty is set

	friend struct cGZWinComboLayout;
};

struct cGZWinComboLayout
{
	typedef char AtComboFlags[offsetof(cGZWinCombo, comboFlags) == 0xDC ? 1 : -1];
	typedef char AtStrings[offsetof(cGZWinCombo, strings) == 0xE0 ? 1 : -1];
	typedef char AtStringCount[offsetof(cGZWinCombo, stringCount) == 0xEC ? 1 : -1];
	typedef char AtHighlightColor[offsetof(cGZWinCombo, highlightColor) == 0x100 ? 1 : -1];
	typedef char AtArrowImage[offsetof(cGZWinCombo, arrowImage) == 0x110 ? 1 : -1];
	typedef char AtComboDownColor[offsetof(cGZWinCombo, comboDownColor) == 0x130 ? 1 : -1];
	typedef char AtStringWidthDirty[offsetof(cGZWinCombo, stringWidthDirty) == 0x137 ? 1 : -1];
	typedef char Size[sizeof(cGZWinCombo) == 0x13C ? 1 : -1];
};

#endif
