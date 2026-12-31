#ifndef SC4_CGZWINSPINNER_H
#define SC4_CGZWINSPINNER_H
// cGZWinSpinner: the framework's spinner, two arrow buttons that count a number up and down, with or without a field that shows the
// number (class ID 0x612CE0C4, constructor 0x009C5327, 0x170 bytes), over the interface cIGZWinSpinner (IID 0x612CE0C3).
// cGZWin is the first base (vtable 0x00AE0B90, 151 slots, all of them cGZWin's), the interface the second at +0xD8 (vtable 0x00AE0DF0).
// Layout: the constructor sets nearly every member, and the interface has a getter or setter for many; the program allocates
// 0x170 bytes for one (0x009C5973).
// Slots: names and argument types come from the Mac build (work/gx/classtables, names/mac64_pairs.tsv), and every method pops the bytes of
// the arguments declared here. Names of parameters, members and constants are ours.
// requery_area and paint_btns_image: the Mac x86 build, by a similar body and by the order of calls; less certain than the rest.
// The enums tSpinnerType, tSpinnerFlag, tMousePos and tFontColorIdx have their names from the Mac signatures; there all but tMousePos belong to cIGZWinSpinner.
#include <stddef.h>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinSpinner.h"
#include "cRZAutoRefCount.h"
#include "cRZColor.h"
#include "cRZRect.h"
#include "cRZTimer.h"

class cGZWinSpinner : public cGZWin, public cIGZWinSpinner
{
public:
	enum tSpinnerType
	{
		kTypeButtonsOnly = 0,
		kTypeButtonsRight = 1,   // the number is left of the buttons
		kTypeButtonsLeft = 2
	};

	enum tSpinnerFlag
	{
		kFlagOutline = 0x1,            // around the number, in the four outline colors
		kFlagFill = 0x2,               // behind the number, in the fill color
		kFlagCaptionFromValue = 0x1000,
		kFlagNumberString = 0x2000,    // cIGZLanguageUtility::MakeNumberString; switches kFlagMoneyString off
		kFlagMoneyString = 0x4000,     // cIGZLanguageUtility::MakeMoneyString; switches kFlagNumberString off
		kFlagImageArea = 0x8000        // the buttons are in buttonImageArea, not in the whole image
	};

	enum tMousePos
	{
		kMouseElsewhere = 0,
		kMouseUpButton = 1,
		kMouseDownButton = 2
	};

	enum tFontColorIdx
	{
		kFontColorNormal = 0,
		kFontColorHover = 1,      // the mouse is over a button
		kFontColorDisabled = 2,
		kFontColorCount = 3
	};

	enum
	{
		kColorNotSet = 0xDEADBEEF
	};

	cGZWinSpinner();   // 0x009C5327

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C4745
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool Init();   // 0x009C4BFE
	virtual bool Shutdown();   // 0x009C4CD5
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009C54A2
	virtual bool GZPaint();   // 0x009C55F3
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009C47D2
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009C5073
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x009C4786
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x009C50E3
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);   // 0x009C47B8
	virtual ~cGZWinSpinner();   // 0x009C5459

	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual bool SetSpinnerType(int32_t type);   // 0x009C5141
	virtual bool GetSpinnerType(int32_t &type) const;   // 0x009C48C0
	virtual bool SetSpinnerFlag(int32_t flags, bool enabled);   // 0x009C5943, passes the call on to set_spinner_flag
	virtual bool GetSpinnerFlag(int32_t flags) const;   // 0x00999055
	virtual int32_t GetValue();   // 0x009C48CE
	virtual bool SetValue(int32_t newValue);   // 0x009C517B: limits it to the least and the greatest; a change tells the notification target, message 0x682876C9
	virtual bool SetMinMax(int32_t min, int32_t max);   // 0x009C48D2
	virtual bool GetMinMax(int32_t &min, int32_t &max);   // 0x009C48E5
	virtual bool SetStepSize(int32_t newStep);   // 0x009C48FC
	virtual bool GetStepSize(int32_t &outStep);   // 0x009C4908
	virtual bool SetImage(cIGZBuffer *image, cRZRect *imageArea);   // 0x009C4D72: without an area the whole image
	virtual bool SetButtonImage(cIGZBuffer *image);   // 0x009C4DD7
	virtual bool GetButtonImage(cIGZBuffer *&image);   // 0x009C4E28
	virtual bool SetButtonImageArea(const cRZRect &imageArea);   // 0x009C4E00
	virtual bool GetButtonImageArea(cRZRect &imageArea);   // 0x009C4772
	virtual bool SetFont(cIGZFont *newFont);   // 0x009C51DB
	virtual bool SetFontStyle(uint32_t style);   // 0x009C4916
	virtual bool GetFontStyle(uint32_t &style);   // 0x009C4950
	virtual bool SetFontColor(int32_t index, uint32_t nativeColor);   // 0x009C495E
	virtual bool SetFontColor(int32_t index, cRZColor color);   // 0x009C594E
	virtual bool GetFontColor(int32_t index, uint32_t &nativeColor);   // 0x009C4995
	virtual bool GetFontColor(int32_t index, cRZColor &color);   // 0x009C49C2
	virtual bool ClearFontColor(int32_t index);   // 0x009C49E0
	virtual bool SetTextAlignment(int32_t newAlignment);   // 0x009C49F3
	virtual bool GetTextAlignment(int32_t &alignment) const;   // 0x009C4A29
	virtual bool SetGutters(uint8_t x, uint8_t y);   // 0x009C521A
	virtual bool GetGutters(uint8_t &x, uint8_t &y) const;   // 0x009C4A5F
	virtual bool SetOutlineColors(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom);   // 0x009C5238, native colors
	virtual bool GetOutlineColors(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom);   // 0x009C4A76, native colors
	virtual bool SetOutlineColor(int32_t index, const cRZColor &color);   // 0x009C4ADF
	virtual bool GetOutlineColor(int32_t index, cRZColor &color);   // 0x009C4B03

	bool calc_mouse_pos(int32_t &pos, int32_t x, int32_t y);   // 0x009C4840, a tMousePos
	bool set_caption_from_value();   // 0x009C4B19
	void requery_area();   // 0x009C4BBC: SetArea with the area it has, for the least size
	void calc_image_area();   // 0x009C4D02
	void paint_btns_flat(int32_t x);   // 0x009C4E36
	void paint_btns_image(int32_t x);   // 0x009C4ED7
	bool set_spinner_flag(int32_t flag, bool enabled);   // 0x009C52A3

protected:
	uint32_t spinnerFlags;                  // +0xDC
	int32_t spinnerType;                    // +0xE0
	uint32_t unknownE4;
	cRZTimer timer;                         // +0xE8, since the button was pressed or the last step
	int32_t repeatDelay;                    // +0x100, a step after this time, 0x190 and then 50 less each time
	int32_t pressedButton;                  // +0x104, a tMousePos
	int32_t hoverButton;                    // +0x108, a tMousePos
	int32_t minValue;                       // +0x10C
	int32_t maxValue;                       // +0x110
	int32_t value;                          // +0x114
	int32_t stepSize;                       // +0x118
	cRZAutoRefCount<cIGZFont> font;         // +0x11C
	uint32_t fontStyle;                     // +0x120
	int16_t lineHeight;                     // +0x124
	uint8_t textAlignment;                  // +0x126
	uint8_t unknown127;
	cRZColor fontColors[kFontColorCount];   // +0x128
	cRZAutoRefCount<cIGZBuffer> buttonImage; // +0x134, four pictures side by side for each button, the up button above the down button
	cRZRect buttonImageArea;                // +0x138
	uint16_t imageLeft;                     // +0x148, of the pictures in use
	uint16_t imageTop;                      // +0x14A
	int32_t buttonWidth;                    // +0x14C
	int32_t buttonHeight;                   // +0x150
	uint8_t gutterX;                        // +0x154
	uint8_t gutterY;                        // +0x155
	uint8_t unknown156[2];
	cRZColor outlineColors[4];              // +0x158, left, top, right, bottom
	uint16_t maxButtonWidth;                // +0x168, without an image and beside a number
	uint16_t minButtonWidth;                // +0x16A, without an image; also the least height of a spinner with buttons only
	uint32_t bevelColor;                    // +0x16C, of the buttons without an image; the constructor does not set it

	friend struct cGZWinSpinnerLayout;
};

struct cGZWinSpinnerLayout
{
	typedef char AtSpinnerFlags[offsetof(cGZWinSpinner, spinnerFlags) == 0xDC ? 1 : -1];
	typedef char AtTimer[offsetof(cGZWinSpinner, timer) == 0xE8 ? 1 : -1];
	typedef char AtRepeatDelay[offsetof(cGZWinSpinner, repeatDelay) == 0x100 ? 1 : -1];
	typedef char AtFont[offsetof(cGZWinSpinner, font) == 0x11C ? 1 : -1];
	typedef char AtFontColors[offsetof(cGZWinSpinner, fontColors) == 0x128 ? 1 : -1];
	typedef char AtButtonImageArea[offsetof(cGZWinSpinner, buttonImageArea) == 0x138 ? 1 : -1];
	typedef char AtButtonWidth[offsetof(cGZWinSpinner, buttonWidth) == 0x14C ? 1 : -1];
	typedef char AtOutlineColors[offsetof(cGZWinSpinner, outlineColors) == 0x158 ? 1 : -1];
	typedef char AtBevelColor[offsetof(cGZWinSpinner, bevelColor) == 0x16C ? 1 : -1];
	typedef char Size[sizeof(cGZWinSpinner) == 0x170 ? 1 : -1];
};

#endif
