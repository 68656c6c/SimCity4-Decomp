#ifndef SC4_CGZWINOPTGRP_H
#define SC4_CGZWINOPTGRP_H
// cGZWinOptGrp: a group of option buttons (Mac build symbols). cGZWin is the first base, the interface cIGZWinOptGrp the second at +0xD8; own members from +0xDC.
// Names of the methods that are not virtual: the Mac editions (names/mac64_pairs.tsv), where they have one. Those of the members are ours.
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cIGZWinOptGrp.h"
#include "cRZColor.h"

class cGZWinOptGrp : public cGZWin, public cIGZWinOptGrp
{
public:
	cGZWinOptGrp();   // 0x009C7BB8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009C7094
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();   // 0x009C70CB
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009C81F7
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009C77BB
	virtual cIGZString &SetCaption(cIGZString const &text);   // 0x009C723F
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x009C721D
	virtual ~cGZWinOptGrp();   // 0x009C7790
	virtual cIGZWin *AsIGZWin();
	virtual bool GetOptGrpFlag(int32_t flag) const;
	virtual bool SetOptGrpFlag(int32_t a, bool b);   // 0x009C7924
	virtual bool SetGutters(uint8_t x, uint8_t y);   // 0x009C7380
	virtual bool GetGutters(int32_t &x, int32_t &y) const;   // 0x009C7398
	virtual bool SetLabelFont(cIGZFont *font);   // 0x009C7960
	virtual bool SetBtnFont(cIGZFont *font);   // 0x009C79E9
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009C7A3B
	virtual bool GetFontColor(int32_t index, uint32_t &color) const;   // 0x009C74DD
	virtual bool ClearFontColor(int32_t index);
	virtual uint32_t GetValue() const;
	virtual bool SetValue(uint32_t id);
	virtual bool OptBtnAdd(uint32_t id, const cIGZString &caption, uint32_t style, cIGZBuffer *image, cRZRect *imageArea);   // 0x009C82A2
	virtual bool OptBtnDelete(uint32_t id);   // 0x009C712F
	virtual bool OptBtnMoveTo(uint32_t id, int32_t a, int32_t b);   // 0x009C717D
	virtual bool OptBtnSize(uint32_t id, int32_t a, int32_t b);   // 0x009C71BE
	virtual bool GetOptBtn(uint32_t id, cIGZWinBtn **out);   // 0x009C71FF
	virtual bool SetBackBMP(cIGZBuffer *bitmap);   // 0x009C7357
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 0x009C7415
	virtual bool GetOutlineColors(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d) const;   // 0x009C7478
	virtual bool SetBtnCLSID(uint32_t clsid);
	virtual bool AutoSize();   // 0x009C792F
	virtual bool LayoutW(int32_t width);
	virtual bool LayoutH(int32_t height);
	virtual bool GetMinMaxInfo(cRZRect &out);   // 0x009C83C2
	virtual void SetAutoFillType(int32_t a, int32_t b);   // 0x009C7328
	virtual bool GetAutoFillType(int32_t &a, int32_t &b) const;   // 0x009C7340
	bool set_opt_grp_flag(uint32_t flag, bool set);   // 0x009C73B1
	bool update_font_flags_label();   // 0x009C7630
	bool update_font_flags_button();   // 0x009C7686
	bool update_label_color();   // 0x009C76E9
	void update_button_colors();   // 0x009C7768
	bool check_btn_font();   // 0x009C7A8A
	bool check_label_font();   // 0x009C7B29
	bool create_main_caption();   // 0x009C7D0A
	bool on_layout(int32_t a, int32_t b);   // 0x009C8002
	bool get_min_max_info_manual(cRZRect *out);   // 0x009C7C6C
	bool get_min_max_info_auto(cRZRect *out);   // 0x009C7E26

protected:
	uint32_t flags;                            // +0xDC
	int32_t unkE0;                             // +0xE0
	int32_t unkE4;                             // +0xE4
	int32_t unkE8;                             // +0xE8
	uint8_t gutterX, gutterY;                  // +0xEC
	uint16_t colorW0, colorW1, colorW2, colorW3;   // +0xEE
	uint32_t unkF8;                            // +0xF8
	cIGZBuffer *backBitmap;                     // +0xFC
	cIGZFont *labelFont;                     // +0x100
	cIGZFont *buttonFont;                     // +0x104
	int32_t stateColors[5];                    // +0x108
};

#endif
