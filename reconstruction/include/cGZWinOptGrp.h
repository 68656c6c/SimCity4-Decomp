#ifndef SC4_CGZWINOPTGRP_H
#define SC4_CGZWINOPTGRP_H
// cGZWinOptGrp: the framework's option group, a window with radio buttons (cIGZWinBtn, child windows) of which one is chosen, and with a
// caption (class ID 0xA1336CC1, constructor 0x009C7BB8, 0x11C bytes), over the interface cIGZWinOptGrp (IID 0xA1336CC0).
// cGZWin is the first base (vtable 0x00AE1300, 151 slots, all of them cGZWin's), the interface the second at +0xD8 (vtable 0x00AE1288).
// Layout: the constructor sets every member, and the interface has a getter or setter for each of them; the program allocates
// 0x11C bytes for one (0x009C7DFF).
// Slots: names and argument types come from the Mac build (work/gx/classtables, names/mac64_pairs.tsv), and every method pops the bytes of
// the arguments declared here (enum arguments of the Mac build are integers here).
// Names of parameters, members and constants are ours, and so is update_button_colors.
// The registry of the window classes (GZWinClassRegistry.cpp) calls the two IDs GZWinOptGrp and IGZWinOptGrp.
#include <stddef.h>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZWinOptGrp.h"

class cIGZBuffer;
class cIGZFont;
class cIGZWinBtn;

class cGZWinOptGrp : public cGZWin, public cIGZWinOptGrp
{
public:
	enum
	{
		kCaptionID = 0x2E3A3E5   // window ID of the caption, a cIGZWinText
	};

	enum
	{
		kFlagCaption = 0x1,
		kFlagButtonLabels = 0x2,            // OptBtnAdd passes it on as button flag 4: the button paints its label
		kFlagFill = 0x4,                    // paints the fill color where there is no background image
		kFlagOutline = 0x8,                 // in the four outline colors
		// set while the color is not the one of the font
		kFlagCaptionColor = 0x100000,
		kFlagCaptionDisabledColor = 0x400000,
		kFlagButtonColor = 0x1000000,
		kFlagButtonHoverColor = 0x2000000,
		kFlagButtonDisabledColor = 0x4000000
	};

	// The Mac build has this enum in cIGZWinOptGrp. In that header it changes the code of 0x0049B070, so it stands here.
	enum tOptGrpFontColorIdx
	{
		kFontColorCaption = 0,
		kFontColorCaptionDisabled = 1,
		kFontColorButton = 2,           // colors 0 and 1 of the buttons
		kFontColorButtonHover = 3,      // colors 2 and 3, under the mouse
		kFontColorButtonDisabled = 4,   // colors 4 and 5
		kFontColorCount = 5
	};

	enum
	{
		kColorNotSet = -1   // check_label_font and check_btn_font take the color of the font instead
	};

	enum AutoFillType
	{
		kFillColumns = 0,   // on_layout puts the buttons below each other, in columns
		kFillNone = 1       // the buttons stay where they are
	};

	cGZWinOptGrp();   // 0x009C7BB8

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C7094
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool Init();   // 0x009C817E
	virtual bool Shutdown();   // 0x009C70CB
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009C81F7
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009C77BB
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x009C723F
	virtual bool GZPaint();   // 0x009C7803
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009BC21D
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x009C721D
	virtual ~cGZWinOptGrp();   // 0x009C7790

	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual bool GetOptGrpFlag(int32_t mask) const;   // 0x00999055
	virtual bool SetOptGrpFlag(int32_t flag, bool enabled);   // 0x009C7924
	virtual bool SetGutters(uint8_t x, uint8_t y);   // 0x009C7380
	virtual bool GetGutters(int32_t &x, int32_t &y) const;   // 0x009C7398
	virtual bool SetLabelFont(cIGZFont *font);   // 0x009C7960
	virtual bool SetBtnFont(cIGZFont *font);   // 0x009C79E9
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009C7A3B
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;   // 0x009C74DD
	virtual bool ClearFontColor(int32_t index);   // 0x009C74FE: back to the color of the font
	virtual uint32_t GetValue() const;   // 0x009D8564
	virtual bool SetValue(uint32_t id);   // 0x009C7288: chooses a button and tells the notification target
	virtual bool OptBtnAdd(uint32_t id, const cIGZString &text, uint32_t unknown, cIGZBuffer *image, cRZRect *imageArea);   // 0x009C82A2
	virtual bool OptBtnDelete(uint32_t id);   // 0x009C712F
	virtual bool OptBtnMoveTo(uint32_t id, int32_t x, int32_t y);   // 0x009C717D
	virtual bool OptBtnSize(uint32_t id, int32_t width, int32_t height);   // 0x009C71BE
	virtual bool GetOptBtn(uint32_t id, cIGZWinBtn **button);   // 0x009C71FF
	virtual bool SetBackBMP(cIGZBuffer *image);   // 0x009C7357
	virtual bool SetOutlineColors(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom);   // 0x009C7415, native colors
	virtual bool GetOutlineColors(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom) const;   // 0x009C7478, native colors
	virtual bool SetBtnCLSID(uint32_t clsid);   // 0x00945E47
	virtual bool AutoSize();   // 0x009C792F: takes the least size
	virtual bool LayoutW(int32_t);   // 0x0093878E
	virtual bool LayoutH(int32_t);   // 0x0093878E
	virtual bool GetMinMaxInfo(cRZRect &info);   // 0x009C83C2: left and top are the least width and height, right and bottom the greatest
	virtual void SetAutoFillType(int32_t type, int32_t height);   // 0x009C7328
	virtual bool GetAutoFillType(int32_t &type, int32_t &height) const;   // 0x009C7340

	static bool enumfunc_enable(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C710F
	static bool enumfunc_btncolors(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7543
	static bool enumfunc_btnfont(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7622
	bool set_opt_grp_flag(int32_t flag, bool enabled);   // 0x009C73B1
	bool update_font_flags_label();   // 0x009C7630
	bool update_font_flags_button();   // 0x009C7686
	bool update_label_color();   // 0x009C76E9
	void update_button_colors();   // 0x009C7768, our name
	bool check_btn_font();   // 0x009C7A8A
	bool check_label_font();   // 0x009C7B29
	bool get_min_max_info_manual(cRZRect &info);   // 0x009C7C6C
	bool create_main_caption();   // 0x009C7D0A
	bool get_min_max_info_auto(cRZRect &info);   // 0x009C7E26
	bool on_layout(int32_t width, int32_t height);   // 0x009C8002

protected:
	uint32_t optGrpFlags;                   // +0xDC
	uint32_t btnCLSID;                      // +0xE0, OptBtnAdd does not use it
	int32_t autoFillType;                   // +0xE4, an AutoFillType
	int32_t autoFillHeight;                 // +0xE8, height of the group with kFillColumns, caption and gutters included
	uint8_t gutterX;                        // +0xEC
	uint8_t gutterY;                        // +0xED
	uint16_t outlineColorLeft;              // +0xEE, the low 16 bits of the packed color (0xFFRRGGBB), so without red
	uint16_t outlineColorTop;               // +0xF0
	uint16_t outlineColorRight;             // +0xF2
	uint16_t outlineColorBottom;            // +0xF4
	uint32_t value;                         // +0xF8, ID of the chosen button, 0: none
	cIGZBuffer *backgroundImage;            // +0xFC
	cIGZFont *labelFont;                    // +0x100
	cIGZFont *btnFont;                      // +0x104
	int32_t fontColors[kFontColorCount];    // +0x108

	friend struct cGZWinOptGrpLayout;
};

struct cGZWinOptGrpLayout
{
	typedef char AtOptGrpFlags[offsetof(cGZWinOptGrp, optGrpFlags) == 0xDC ? 1 : -1];
	typedef char AtOutlineColorLeft[offsetof(cGZWinOptGrp, outlineColorLeft) == 0xEE ? 1 : -1];
	typedef char AtValue[offsetof(cGZWinOptGrp, value) == 0xF8 ? 1 : -1];
	typedef char AtBtnFont[offsetof(cGZWinOptGrp, btnFont) == 0x104 ? 1 : -1];
	typedef char AtFontColors[offsetof(cGZWinOptGrp, fontColors) == 0x108 ? 1 : -1];
	typedef char Size[sizeof(cGZWinOptGrp) == 0x11C ? 1 : -1];
};

#endif
