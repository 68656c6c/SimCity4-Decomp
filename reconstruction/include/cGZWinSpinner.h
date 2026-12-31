#ifndef SC4_CGZWINSPINNER_H
#define SC4_CGZWINSPINNER_H
// cGZWinSpinner: a number with two buttons (Mac build symbols). cGZWin is the first base, the interface cIGZWinSpinner the second at +0xD8; own members from +0xDC.
// Names of the methods that are not virtual: the Mac editions (names/mac64_pairs.tsv), where they have one. Those of the members are ours.
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cIGZWinSpinner.h"
#include "cRZColor.h"
#include "cRZTimer.h"

class cGZWinSpinner : public cGZWin, public cIGZWinSpinner
{
public:
	cGZWinSpinner();   // 0x009C5327

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C4745
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();   // 0x009C4CD5
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009C47D2
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009C5073
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009C4786
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009C50E3
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);   // 0x009C47B8
	virtual ~cGZWinSpinner();   // 0x009C5459
	virtual cIGZWin *AsIGZWin();
	virtual bool SetSpinnerType(int32_t type);   // 0x009C5141
	virtual bool GetSpinnerType(int32_t &type) const;   // 0x009C48C0
	virtual bool SetSpinnerFlag(int32_t flag, bool enabled);   // 0x009C5943, passes the call on to set_spinner_flag
	virtual bool GetSpinnerFlag(int32_t flag) const;
	virtual int32_t GetValue();   // 0x009C48CE
	virtual bool SetValue(int32_t value);   // 0x009C517B
	virtual bool SetMinMax(int32_t min, int32_t max);   // 0x009C48D2
	virtual bool GetMinMax(int32_t &min, int32_t &max);   // 0x009C48E5
	virtual bool SetStepSize(int32_t value);   // 0x009C48FC
	virtual bool GetStepSize(int32_t &value);   // 0x009C4908
	virtual bool SetImage(cIGZBuffer *image, cRZRect *area);   // 0x009C4D72
	virtual bool SetButtonImage(cIGZBuffer *image);   // 0x009C4DD7
	virtual bool GetButtonImage(cIGZBuffer *&image);   // 0x009C4E28
	virtual bool SetButtonImageArea(const cRZRect &area);   // 0x009C4E00
	virtual bool GetButtonImageArea(cRZRect &area);   // 0x009C4772
	virtual bool SetFont(cIGZFont *newFont);   // 0x009C51DB
	virtual bool SetFontStyle(uint32_t style);   // 0x009C4916
	virtual bool GetFontStyle(uint32_t &style);   // 0x009C4950
	virtual bool SetFontColor(int32_t index, cRZColor color);   // 0x009C594E
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009C495E
	virtual bool GetFontColor(int32_t index, cRZColor &color);   // 0x009C49C2
	virtual bool GetFontColor(int32_t index, uint32_t &color);   // 0x009C4995
	virtual bool ClearFontColor(int32_t index);   // 0x009C49E0
	virtual bool SetTextAlignment(int32_t value);   // 0x009C49F3
	virtual bool GetTextAlignment(int32_t &value) const;
	virtual bool SetGutters(uint8_t x, uint8_t y);   // 0x009C521A
	virtual bool GetGutters(uint8_t &x, uint8_t &y) const;   // 0x009C4A5F
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 0x009C5238
	virtual bool GetOutlineColors(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d);   // 0x009C4A76
	virtual bool SetOutlineColor(int32_t index, const cRZColor &color);   // 0x009C4ADF
	virtual bool GetOutlineColor(int32_t index, cRZColor &color);   // 0x009C4B03
	bool calc_mouse_pos(int32_t *pos, int32_t x, int32_t z);   // 0x009C4840
	bool set_spinner_flag(int32_t flag, bool enabled);   // 0x009C52A3
	bool set_caption_from_value();   // 0x009C4B19
	void requery_area();           // 0x009C4BBC
	void calc_image_area();         // 0x009C4D02
	void paint_btns_flat(int32_t x);   // 0x009C4E36
	void paint_btns_image(int32_t x);   // 0x009C4ED7

protected:
	uint32_t spinnerFlags;                    // +0xDC
	int32_t spinnerType;                      // +0xE0
	uint32_t unknownE4;
	cRZTimer timer;                         // +0xE8
	int32_t repeatDelay;                      // +0x100
	int32_t pressedButton;                    // +0x104
	int32_t hoverButton;                      // +0x108
	int32_t minValue;                         // +0x10C
	int32_t maxValue;                         // +0x110
	int32_t value;                            // +0x114
	int32_t stepSize;                         // +0x118
	cRZAutoRefCount<cIGZFont> font;   // +0x11C
	uint32_t fontStyle;                       // +0x120
	int16_t lineHeight;                       // +0x124
	uint8_t textAlignment;                    // +0x126
	uint8_t unknown127;
	cRZColor fontColors[3];                 // +0x128
	cRZAutoRefCount<cIGZBuffer> buttonImage;   // +0x134
	cRZRect buttonImageArea;                  // +0x138
	uint16_t imageLeft;                       // +0x148, of the area in use (0x009C4D02)
	uint16_t imageTop;                        // +0x14A
	int32_t buttonWidth;                      // +0x14C
	int32_t buttonHeight;                     // +0x150
	uint8_t gutterX, gutterY;                 // +0x154
	uint8_t unknown156[2];
	cRZColor outlineColors[4];              // +0x158
	uint16_t maxButtonWidth;                  // +0x168, without an image (0x009C54A2)
	uint16_t minButtonWidth;                  // +0x16A, without an image; also the least height if spinnerType is 0
	uint32_t bevelColor;                      // +0x16C, of the buttons without an image (0x009C4E36)
};

#endif
