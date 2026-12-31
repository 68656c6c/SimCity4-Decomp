#ifndef SC4_CGZWINBTN_H
#define SC4_CGZWINBTN_H
// cGZWinBtn: the framework's button (Mac build symbols). The interface cIGZWinBtn (IID 0x8810) is the first base, cGZWin the second at +4, so
// the overrides of cGZWin get `this` + 4; own members from +0xDC. Slots 51 and 52 of the first vtable (0x00ADDA20) are ButtonActivated and ButtonRightClicked.
// Names of the methods that are not virtual: the Mac editions (names/mac64_pairs.tsv), where they have one. Those of the members are ours.
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"
#include "cRZAutoRefCount.h"
#include "cRZCallbackTimer.h"
#include "cRZRect.h"
#include "cRZString.h"

class cGZWinBtn : public cIGZWinBtn, public cGZWin
{
public:
	cGZWinBtn();   // 0x009B1C27
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009AFFD3
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009B1A3B
	virtual bool Init();   // 0x009B038A
	virtual bool Shutdown();   // 0x009B10D0
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009B1397
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009B112D
	virtual void SetKeyEquivalent(uint32_t value);   // 0x009B0005
	virtual bool GZPaint();   // 0x009B167D
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009B16B0
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009B1722
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags); // 0x0092973B
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009B176C
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);   // 0x009B17EF
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009B187C
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);   // 0x009B1923
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);   // 0x009B19FF
	virtual bool GZOnMouseEnter(cIGZWin *previous);   // 0x009B1BE4
	virtual bool GZOnMouseExit(cIGZWin *data);   // 0x009B19E0
	virtual ~cGZWinBtn();   // 0x009B1DA8
	virtual cIGZWin *AsIGZWin();
	virtual bool GetBtnFlag(int32_t flag) const;   // 0x009A62BC
	virtual bool SetBtnFlag(int32_t flag, bool value);   // 0x009B14DF
	virtual bool ToggleOn();   // 0x009B1BC2
	virtual bool ToggleOff();   // 0x009B1BCC
	virtual bool IsOn() const;   // 0x009B048D
	virtual bool SetChecked(bool value);   // 0x009B1BD6
	virtual bool IsChecked() const;
	virtual int32_t GetStyle();   // 0x009B002D
	virtual bool SetStyle(int32_t style, cIGZBuffer *image, const cRZRect *area);   // 0x009B1179
	virtual bool SetButtonStyle(int32_t style);   // 0x009B0497
	virtual int32_t GetImageW() const;   // 0x009B0559
	virtual int32_t GetImageH() const;   // 0x009B0568
	virtual bool GetImageArea(cRZRect &area) const;   // 0x009B005E
	virtual bool SetBuffer(cIGZBuffer *image);   // 0x009B0338
	virtual bool GetBuffer(cIGZBuffer *&image) const;   // 0x009B10BF
	virtual bool SetFont(cIGZFont *font);   // 0x009B12EF
	virtual bool SetFontStyle(uint32_t style);   // 0x009B0507
	virtual bool GetFontStyle(uint32_t &style);   // 0x009B0045
	virtual bool SetFontColor(int32_t index, cRZColor color);   // 0x009B0174
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009B014F
	virtual bool GetFontColor(int32_t index, cRZColor &color) const;   // 0x009B0FF1
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;   // 0x009B01AB
	virtual bool ClearFontColor(int32_t index);   // 0x009B01CC
	virtual bool SetCaptionStyle(int32_t style);   // 0x009B1291
	virtual bool GetCaptionStyle(int32_t &style) const;   // 0x009B0034
	virtual bool SetGutters(uint8_t a, uint8_t b, uint8_t c, uint8_t d);   // 0x009B0F9E
	virtual bool SetGutters(uint8_t a, uint8_t b);   // 0x009B0075
	virtual bool GetGutters(int32_t &a, int32_t &b, int32_t &c, int32_t &d) const;   // 0x009B0116
	virtual bool GetGutters(int32_t &a, int32_t &b) const;   // 0x009B008D
	virtual bool FitSizeToContent();   // 0x009B0776
	virtual bool GetMinMaxInfo(cRZRect &info) const;
	virtual bool SetTipText(const cIGZString &text);   // 0x009B01DF
	virtual bool GetTipText(cIGZString &text) const;   // 0x009B022D
	virtual bool ClearTipText();   // 0x009B1C0C
	virtual bool SetTipPlacementType(int32_t type);   // 0x009B0243
	virtual bool GetTipPlacementType(int32_t &type) const;   // 0x009B0252
	virtual bool SetTipPlacementOffsets(int32_t x, int32_t y);   // 0x009B0263
	virtual bool GetTipPlacementOffsets(int32_t &x, int32_t &y) const;   // 0x009B0280
	virtual bool SetTipColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);   // 0x009B029F
	virtual bool GetTipColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) const;   // 0x009B02C3
	virtual void Flash(uint32_t count, uint32_t period);   // 0x009B1058
	virtual bool SetSoundID(int32_t type, uint32_t soundID);   // 0x009B02EF
	virtual uint32_t GetSoundID(int32_t type) const;   // 0x009B0303
	virtual void SetID(uint32_t id);   // 0x009AFFF5
	virtual uint32_t GetID() const;   // 0x009AFFFD
	virtual cIGZString &SetCaption(const cIGZString &text);
	virtual cIGZString *GetCaption() const;   // 0x009B00AC
	virtual bool ButtonActivated();   // 0x009B00B4
	virtual bool ButtonRightClicked();   // 0x009B00E9

	bool set_btn_flag(int32_t flag, bool value);   // 0x009B13DD
	void play_sound(int32_t type);                 // 0x009B071A
	void update_text_size();                       // 0x009B09B7
	void update_text_pos(const cRZRect *area);     // 0x009B0B87
	bool on_layout(int32_t width, int32_t height); // 0x009B0C08
	bool hide_tip();                               // 0x009B101E
	bool show_tip();                               // 0x009B1AC0
	static void __cdecl FlashTick(void *arg);      // 0x009B0311; the Mac build has a function outside the class, flash_timer_callback
	bool btn_paint_bmp();                          // 0x009B0575
	bool btn_paint_flat();                         // 0x009B066C
	void btn_paint_label();                        // 0x009B1541

protected:
	const std::string &CaptionString() const
	{
		return *reinterpret_cast<const std::string *>(reinterpret_cast<const char *>(&caption) + 4);
	}
	std::string &TipString()
	{
		return *reinterpret_cast<std::string *>(reinterpret_cast<char *>(&tipText) + 4);
	}

	uint32_t btnFlags;                     // +0xDC
	cRZString unusedString;                // +0xE0
	int16_t textX, textY;                  // +0xF4
	int16_t textW, textH;                  // +0xF8
	int32_t captionStyle;                  // +0xFC
	uint16_t captionAlign;                 // +0x100
	uint8_t gutterL, gutterT, gutterR, gutterB;   // +0x102
	cRZAutoRefCount<cIGZFont> font;       // +0x108
	uint32_t fontStyle;                    // +0x10C
	uint32_t fontColors[6];                // +0x110 (0x8000000: unset)
	uint32_t soundIDs[3];                  // +0x128
	int32_t style;                         // +0x134
	int32_t state;                         // +0x138
	cRZRect imageRect;                     // +0x13C
	int32_t drawX, drawY, drawZ;           // +0x14C
	cRZAutoRefCount<cIGZBuffer> image;    // +0x158
	cRZString tipText;                     // +0x15C
	uint32_t tipHandle;                    // +0x170
	uint32_t tipFlags;                     // +0x174
	int16_t tipOffsetX, tipOffsetY;        // +0x178
	uint32_t tipColors[3];                 // +0x17C
	uint32_t flashCount;                   // +0x188
	cRZCallbackTimer flashTimer;           // +0x18C
};

#endif
