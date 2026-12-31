// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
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
#include "models/RZSysServPtr.h"
#include "cIGZWinCombo.h"
#include "cIGZWinTextEdit.h"
#include "cStrList.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)
// ---- cGZWinCombo_009CE9C0 (Mac name; interface id 0x412CE496 at +0xD8): a combo box.
// Vtables 0xAE2970 (window, own virtuals from slot 151) and 0xAE2BE8
// (cIGZWinCombo, 42 slots). A text edit child (id 0x53430D98) shows the
// selection; the arrow button is drawn by the combo itself.

class cGZWinTextEditX_009CE9C0
{
public:
	cGZWinTextEditX_009CE9C0(uint32_t id);   // 0x009C01AF
	uint8_t data[0x290];
};

class cGZWinCombo_009CE9C0 : public cGZWin, public cIGZWinCombo
{
public:
	cGZWinCombo_009CE9C0(bool editable);   // 0x009CF772
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinCombo_009CE9C0();
	virtual cIGZWinTextEdit *GetTextEdit_009CE9C0();
	virtual bool create_text_edit_009CE9C0();
	virtual bool get_string_address_from_index_009CE9C0(int32_t index, void **node);
	virtual bool layout(int32_t width, int32_t height);
	virtual bool do_drop_down();   // 0x009CF3C8
	virtual bool send_combo_changed_msg_009CE9C0();
	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual cIGZWinTextEdit *GetLineInput();   // 0x0092EC14
	virtual cIGZWinTextEdit *GetTextEdit();
	virtual void SetFlag(int32_t flags);
	virtual void SetFlags(int32_t flags);
	virtual void ClearFlag(int32_t flags);
	virtual bool IsFlagSet(int32_t flag);   // 0x00999055
	virtual int32_t GetFlags();   // 0x009D7E63
	virtual void SetFont(cIGZFont *font);
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;
	virtual uint32_t GetFontColor(int32_t index) const;
	virtual void ClearFontColor(int32_t index);
	virtual bool SetHighlightColor(uint32_t color);
	virtual bool GetHighlightColor(uint32_t &color) const;
	virtual bool SetHighlightFillAlpha(float alpha);
	virtual bool GetHighlightFillAlpha(float &alpha) const;
	virtual bool GetEditable() const;
	virtual bool SetEditable(bool editable);
	virtual bool SetDropDownOutlineColor(uint32_t color);
	virtual bool GetDropDownOutlineColor(uint32_t &color) const;
	virtual bool RemoveString(int32_t index);
	virtual bool RemoveString(const cIGZString &);
	virtual void RemoveAllStrings();
	virtual bool InsertString(const cIGZString &text, int32_t index);
	virtual bool SetSelection(int32_t index, bool notify);
	virtual bool GetSelection(int32_t &index, cIGZString &text) const;
	virtual int32_t GetSelection() const;
	virtual bool GetStringFromIndex(int32_t index, cIGZString &text) const;
	virtual bool GetIndexFromString(int32_t &index, const cIGZString &text) const;
	virtual bool SetComboDownArrow(cIGZBuffer *image, const cRZRect *rect);
	virtual bool GetComboDownArrow(cIGZBuffer *&image, cRZRect &rect) const;
	virtual bool SetComboDownColor(uint32_t value);
	virtual bool GetComboDownColor(uint32_t &value) const;
	virtual bool SetBtnGutter(int8_t value);
	virtual bool GetBtnGutter(int8_t &value) const;
	virtual bool SetTextGutters(int8_t x, int8_t y);
	virtual bool GetTextGutters(int8_t &x, int8_t &y) const;
	virtual bool GetMinMaxInfo(cRZRect &info);

protected:
	uint32_t flags;                // +0xDC
	cStrList stringList;           // +0xE0 (the std::list of strings)
	int32_t selection;             // +0xE4
	bool locked;                   // +0xE8
	uint8_t pad1[3];
	int32_t stringCount;           // +0xEC
	cIGZUnknown *font;             // +0xF0
	uint32_t fontColors[3];        // +0xF4
	uint32_t highlightColor;       // +0x100
	float highlightAlpha;          // +0x104
	uint32_t outlineColor;         // +0x108
	bool editable;                 // +0x10C
	uint8_t pad2[3];
	cIGZUnknown *arrowImage;       // +0x110
	int32_t imgLeft;               // +0x114
	int32_t imgTop;                // +0x118
	int32_t frameW;                // +0x11C
	int32_t frameH;                // +0x120
	int32_t arrowX;                // +0x124
	int32_t arrowY;                // +0x128
	int32_t frameX;                // +0x12C
	int32_t arrowColor;            // +0x130
	int8_t btnWidth;               // +0x134
	int8_t textGutterX;            // +0x135
	int8_t textGutterY;            // +0x136
	bool dirty;                    // +0x137
	uint32_t unknown138;           // +0x138
};

#pragma code_seg(".text$009CE9C0")
uint32_t cGZWinCombo_009CE9C0::SetFlag(uint32_t flag, bool value)
{
	if ((flag & 2) && locked)
		return 0;
	uint32_t result = cGZWin::SetFlag(flag, value);
	switch (flag)
	{
	case 2:
	{
		cIGZWinTextEdit *te = GetTextEdit_009CE9C0();
		if (value) { te->AsIGZWin()->SetFlag(2, true); frameX = frameW + imgLeft; }
		else { te->AsIGZWin()->SetFlag(2, false); frameX = imgLeft; }
		InvalidateSelfAndParents();
		break;
	}
	}
	return result;
}


#pragma optimize("y", on)


#pragma optimize("y", on)


#pragma code_seg()
