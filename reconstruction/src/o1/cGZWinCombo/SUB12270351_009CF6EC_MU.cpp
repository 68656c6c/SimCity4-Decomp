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
#include "cIGZString.h"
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
// ---- cGZWinCombo_009CF6EC (Mac name; interface id 0x412CE496 at +0xD8): a combo box.
// Vtables 0xAE2970 (window, own virtuals from slot 151) and 0xAE2BE8
// (cIGZWinCombo, 42 slots). A text edit child (id 0x53430D98) shows the
// selection; the arrow button is drawn by the combo itself.

class cIGZStrX_009CF6EC : public cIGZUnknown
{
public:
	virtual void u03_009CF6EC() = 0; virtual void u04_009CF6EC() = 0; virtual void u05_009CF6EC() = 0; virtual void u06_009CF6EC() = 0;
	virtual void u07_009CF6EC() = 0; virtual void u08_009CF6EC() = 0; virtual void u09_009CF6EC() = 0;
	virtual bool IsEqual(const void *other, bool caseSensitive) = 0;   // slot 10
	virtual void u11_009CF6EC() = 0; virtual void u12_009CF6EC() = 0; virtual void u13_009CF6EC() = 0;
	virtual void CopyFrom_009CF6EC(void *other) = 0;   // slot 14
};

class cIGZImgX_009CF6EC : public cIGZUnknown
{
public:
	virtual void u03_009CF6EC() = 0; virtual void u04_009CF6EC() = 0; virtual void u05_009CF6EC() = 0; virtual void u06_009CF6EC() = 0;
	virtual void u07_009CF6EC() = 0; virtual void u08_009CF6EC() = 0;
	virtual int32_t GetWidth() = 0;   // 9
	virtual int32_t GetHeight() = 0;   // 10
};

class cIGZDrawSvcC_009CF6EC : public cIGZUnknown
{
public:
	virtual void u03_009CF6EC() = 0; virtual void u04_009CF6EC() = 0;
	virtual cIGZUnknown *GetFont(uint32_t id) = 0;   // slot 5
	virtual void u06_009CF6EC() = 0;
	virtual cIGZUnknown *GetImage_009CF6EC(uint32_t id) = 0;   // slot 7
	virtual void u08_009CF6EC() = 0; virtual void u09_009CF6EC() = 0; virtual void u10_009CF6EC() = 0; virtual void u11_009CF6EC() = 0;
	virtual void u12_009CF6EC() = 0; virtual void u13_009CF6EC() = 0; virtual void u14_009CF6EC() = 0; virtual void u15_009CF6EC() = 0;
	virtual void u16_009CF6EC() = 0; virtual void u17_009CF6EC() = 0; virtual void u18_009CF6EC() = 0; virtual void u19_009CF6EC() = 0;
	virtual void u20_009CF6EC() = 0; virtual void u21_009CF6EC() = 0; virtual void u22_009CF6EC() = 0; virtual void u23_009CF6EC() = 0;
	virtual void u24_009CF6EC() = 0; virtual void u25_009CF6EC() = 0; virtual void u26_009CF6EC() = 0; virtual void u27_009CF6EC() = 0;
	virtual void u28_009CF6EC() = 0; virtual void u29_009CF6EC() = 0; virtual void u30_009CF6EC() = 0; virtual void u31_009CF6EC() = 0;
	virtual uint32_t GetColorValue(uint32_t id) = 0;   // slot 32
};
cIGZDrawSvcC_009CF6EC *RZGetDrawSvcC_009CF6EC();   // 0x00913C72

struct cStrNode;
inline cStrIter cStrList::begin() { return cStrIter(((cStrNode *)node)->next); }
inline cStrIter cStrList::end() { return cStrIter((cStrNode *)node); }

void __cdecl ComboDrawArrow_009CF6EC(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, uint32_t a, uint32_t b);   // 0x008D9900
class cBaseTEX_009CF6EC
{
public:
	virtual void Unused0_009CF6EC();
	uint8_t pad[0xd4];
};
class cTEObjX_009CF6EC : public cBaseTEX_009CF6EC, public cIGZWinTextEdit
{
public:
	cTEObjX_009CF6EC(uint32_t id);   // 0x009C01AF
	uint8_t pad2[0x290 - 0xdc];
};
class cIGZCOMX_009CF6EC
{
public:
	virtual bool u0_009CF6EC(); virtual bool u1_009CF6EC(); virtual bool u2_009CF6EC();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr);
};
cIGZCOMX_009CF6EC *GZCOMX_009CF6EC();   // 0x0090DDF1

class cIGZFontW_009CF6EC
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void u03_009CF6EC(); virtual void u04_009CF6EC(); virtual void u05_009CF6EC(); virtual void u06_009CF6EC(); virtual void u07_009CF6EC();
	virtual void u08_009CF6EC(); virtual void u09_009CF6EC(); virtual void u10_009CF6EC(); virtual void u11_009CF6EC(); virtual void u12_009CF6EC();
	virtual void u13_009CF6EC(); virtual void u14_009CF6EC(); virtual void u15_009CF6EC(); virtual void u16_009CF6EC(); virtual void u17_009CF6EC();
	virtual void u18_009CF6EC(); virtual void u19_009CF6EC(); virtual void u20_009CF6EC(); virtual void u21_009CF6EC(); virtual void u22_009CF6EC();
	virtual void u23_009CF6EC(); virtual void u24_009CF6EC(); virtual void u25_009CF6EC(); virtual void u26_009CF6EC(); virtual void u27_009CF6EC();
	virtual void u28_009CF6EC(); virtual void u29_009CF6EC(); virtual void u30_009CF6EC(); virtual void u31_009CF6EC(); virtual void u32_009CF6EC();
	virtual void u33_009CF6EC(); virtual void u34_009CF6EC(); virtual void u35_009CF6EC(); virtual void u36_009CF6EC(); virtual void u37_009CF6EC();
	virtual void u38_009CF6EC(); virtual void u39_009CF6EC(); virtual void u40_009CF6EC(); virtual void u41_009CF6EC(); virtual void u42_009CF6EC();
	virtual void u43_009CF6EC(); virtual void u44_009CF6EC(); virtual void u45_009CF6EC(); virtual void u46_009CF6EC(); virtual void u47_009CF6EC();
	virtual int32_t Width(const char *text, uint32_t length);   // 48
};
class cBaseLBX_009CF6EC
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	uint8_t pad[0xd4];
};
class cIGZLBY_009CF6EC
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();   // 3
	virtual void u04_009CF6EC(); virtual void u05_009CF6EC(); virtual void u06_009CF6EC();
	virtual void AddItem(const cRZString *text, int32_t index, int32_t flag);   // 7
	virtual void u08_009CF6EC(); virtual void u09_009CF6EC();
	virtual void SelectItem(int32_t index, bool notify);   // 10
	virtual void u11_009CF6EC(); virtual void u12_009CF6EC(); virtual void u13_009CF6EC(); virtual void u14_009CF6EC(); virtual void u15_009CF6EC();
	virtual void u16_009CF6EC(); virtual void u17_009CF6EC(); virtual void u18_009CF6EC(); virtual void u19_009CF6EC(); virtual void u20_009CF6EC();
	virtual void u21_009CF6EC(); virtual void u22_009CF6EC(); virtual void u23_009CF6EC(); virtual void u24_009CF6EC(); virtual void u25_009CF6EC();
	virtual void u26_009CF6EC(); virtual void u27_009CF6EC(); virtual void u28_009CF6EC(); virtual void u29_009CF6EC(); virtual void u30_009CF6EC();
	virtual void u31_009CF6EC(); virtual void u32_009CF6EC(); virtual void u33_009CF6EC(); virtual void u34_009CF6EC(); virtual void u35_009CF6EC();
	virtual void u36_009CF6EC(); virtual void u37_009CF6EC();
	virtual void SetFont_009CF6EC(cIGZFontW_009CF6EC *font);   // 38
	virtual void SetColorIdx(int32_t index, uint32_t color);   // 39
	virtual void u40_009CF6EC(); virtual void u41_009CF6EC();
	virtual void SetColorC(uint32_t color);   // 42
	virtual void u43_009CF6EC(); virtual void u44_009CF6EC(); virtual void u45_009CF6EC();
	virtual void SetAlpha(float value);   // 46
	virtual void u47_009CF6EC(); virtual void u48_009CF6EC(); virtual void u49_009CF6EC(); virtual void u50_009CF6EC();
	virtual void SetFlag35(bool v);   // 51
	virtual void u52_009CF6EC(); virtual void u53_009CF6EC(); virtual void u54_009CF6EC();
	virtual void SetColors2(uint32_t a, uint32_t b);   // 55
	virtual void u56_009CF6EC();
	virtual void SetBytes54(uint8_t a, uint8_t b);   // 57
	virtual void u58_009CF6EC();
	virtual void SetBytes56(uint8_t a, uint8_t b);   // 59
};
class cLBObjX_009CF6EC : public cBaseLBX_009CF6EC, public cIGZLBY_009CF6EC
{
public:
	cLBObjX_009CF6EC(bool flag);   // 0x009CA883
	uint8_t pad2[0x168 - 0xdc];
};

class cGZWinCombo_009CF6EC : public cGZWin, public cIGZWinCombo
{
public:
	cGZWinCombo_009CF6EC(bool editable);   // 0x009CF772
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
	virtual ~cGZWinCombo_009CF6EC();
	virtual cIGZWinTextEdit *get_text_edit_009CF6EC();
	virtual bool create_text_edit_009CF6EC();
	virtual bool get_string_address_from_index_009CF6EC(int32_t index, void **node);
	virtual bool layout(int32_t width, int32_t height);
	virtual bool do_drop_down_009CF6EC();   // 0x009CF3C8
	virtual bool send_combo_changed_msg_009CF6EC();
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
	virtual uint32_t GetFontColor(int32_t) const;
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;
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
	virtual int32_t GetSelection() const;
	virtual bool GetSelection(int32_t &index, cIGZString &text) const;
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

// (header shared with f163_combo.cpp)
inline bool CmbAlt_009CF6EC(uint32_t m) { return ((m >> 2) & 1) != 0; }
#pragma code_seg(".text$009CF6EC")
bool cGZWinCombo_009CF6EC::RemoveString(int32_t index)
{
    if (index > stringCount - 1)
    {
        return false;
    }
    int32_t i = 0;
    if (index == 0)
    {
        stringList.pop_front();
        stringCount--;
        dirty = true;
        return true;
    }
    else
    {
        for (cStrIter it = stringList.begin(); it.node != (cStrNode *)stringList.node; it.node = it.node->next)
        {
            if (i == index)
            {
                stringList.erase(it);
                stringCount--;
                dirty = true;
                return true;
            }
            i++;
        }
        return false;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
