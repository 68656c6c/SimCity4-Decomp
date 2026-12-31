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
#include "cIGZWinOptGrp.h"
#include "cGZWinOptGrp.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

// ---- cGZWinOptGrp (name from the registry: "GZWinOptGrp" = class 0xA1336CC1,
// interface id 0xA1336CC0 at +0xD8; names inferred). A container window that
// lays its children out in rows, with images and colours per state.
struct cWords4
{
	cWords4() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
	uint16_t w[4];
};

class cIGZAsWinObj : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
	virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11();
	virtual void U12(); virtual void U13(); virtual void U14(); virtual void U15();
	virtual void U16(); virtual void U17(); virtual void U18();
	virtual void Slot19(uint32_t arg);   // slot 19
};

class cIGZOptGrpService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZFont *GetFont(uint32_t id);   // slot 5
};
typedef cRZSysServPtrGame<cIGZOptGrpService, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr;   // ctor 0x007B2480, dtor 0x007B24B0

class cIGZChildText : public cIGZUnknown
{
public:
	virtual void U03();
	virtual void SetText(cIGZString *text);   // slot 4
	virtual void Slot5(uint32_t a, uint32_t b);
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09();
	virtual void SetColor(uint32_t color);   // slot 10
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17();
	virtual void SetFont(cIGZUnknown *font);   // slot 18
};

bool __cdecl OptGrpEnumCb7543(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7543

#pragma code_seg(".text$009C7094")
bool cGZWinOptGrp::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0xA1336CC0:
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinOptGrp *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C70CB")
bool cGZWinOptGrp::Shutdown()
{
	HideWindow();
	if (backBitmap)
	{
		backBitmap->Release();
		backBitmap = 0;
	}
	SetLabelFont(0);
	SetBtnFont(0);
	cGZWin::Shutdown();
	return true;
}

#pragma code_seg(".text$009C721D")
bool cGZWinOptGrp::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command != 0x287259F6)
		return false;
	SetValue(data);
	return true;
}

#pragma code_seg(".text$009C7328")
void cGZWinOptGrp::SetAutoFillType(int32_t a, int32_t b)
{
	unkE4 = a;
	unkE8 = b > 0 ? b : 1;
}

#pragma code_seg(".text$009C7340")
bool cGZWinOptGrp::GetAutoFillType(int32_t &a, int32_t &b) const
{
	a = unkE4;
	b = unkE8;
	return true;
}

#pragma code_seg(".text$009C7357")
bool cGZWinOptGrp::SetBackBMP(cIGZBuffer *obj)
{
	if (obj)
		obj->AddRef();
	if (backBitmap)
		backBitmap->Release();
	backBitmap = obj;
	return true;
}

#pragma code_seg(".text$009C7380")
bool cGZWinOptGrp::SetGutters(uint8_t x, uint8_t y)
{
	gutterX = x;
	gutterY = y;
	AutoSize();
	return true;
}

#pragma code_seg(".text$009C7398")
bool cGZWinOptGrp::GetGutters(int32_t &x, int32_t &y) const
{
	x = gutterX;
	y = gutterY;
	return true;
}

#pragma code_seg(".text$009C7415")
bool cGZWinOptGrp::SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	colorW0 = ConvertNativeToPackedRGB(a);
	colorW1 = ConvertNativeToPackedRGB(b);
	colorW2 = ConvertNativeToPackedRGB(c);
	colorW3 = ConvertNativeToPackedRGB(d);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C7478")
bool cGZWinOptGrp::GetOutlineColors(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d) const
{
	a = const_cast<cGZWinOptGrp *>(this)->ConvertPackedRGBToNative(colorW0);
	b = const_cast<cGZWinOptGrp *>(this)->ConvertPackedRGBToNative(colorW1);
	c = const_cast<cGZWinOptGrp *>(this)->ConvertPackedRGBToNative(colorW2);
	d = const_cast<cGZWinOptGrp *>(this)->ConvertPackedRGBToNative(colorW3);
	return true;
}

#pragma code_seg(".text$009C74DD")
bool cGZWinOptGrp::GetFontColor(int32_t index, uint32_t &color) const
{
	if (index < 5 && stateColors[index] != -1)
	{
		color = stateColors[index];
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C7790")
cGZWinOptGrp::~cGZWinOptGrp()
{
	cGZWinOptGrp::Shutdown();
}

#pragma code_seg(".text$009C7924")
bool cGZWinOptGrp::SetOptGrpFlag(int32_t a, bool b)
{
	return set_opt_grp_flag(a, b);
}

#pragma code_seg(".text$009C7A3B")
bool cGZWinOptGrp::SetFontColor(int32_t index, uint32_t color)
{
	stateColors[index] = color;
	if (index >= 0)
	{
		if (index > 1)
		{
			if (index <= 4)
			{
				update_font_flags_button();
				update_button_colors();
				return true;
			}
		}
		else
		{
			update_font_flags_label();
			update_label_color();
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C7BB8")
cGZWinOptGrp::cGZWinOptGrp()
	: unkE0(0), unkE4(0), colorW0(0), colorW1(0), colorW2(0), colorW3(0), unkF8(0), backBitmap(0), labelFont(0), buttonFont(0)
{
	flags = 0xB;
	unkE8 = 0x80;
	gutterX = 4;
	gutterY = 4;
	for (int i = 0; i < 5; i++)
		stateColors[i] = -1;
}

#pragma code_seg(".text$009C7DFF")
cIGZUnknown *CreateClassA1336CC1()
{
	return static_cast<cIGZWinOptGrp *>(new cGZWinOptGrp());
}

#pragma code_seg(".text$009C710F")
bool __cdecl OptGrpEnumSetFlag2(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	((cIGZAsWinObj *)object)->AsIGZWin()->SetFlag(2, *(bool *)context);
	return true;
}

#pragma code_seg(".text$009C712F")
bool cGZWinOptGrp::OptBtnDelete(uint32_t id)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		ChildDelete(win);
		if (unkF8 == id)
			unkF8 = 0;
		InvalidateParentChain();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C717D")
bool cGZWinOptGrp::OptBtnMoveTo(uint32_t id, int32_t a, int32_t b)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->GZWinMoveTo(a, b);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71BE")
bool cGZWinOptGrp::OptBtnSize(uint32_t id, int32_t a, int32_t b)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->SetSize(a, b);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71FF")
bool cGZWinOptGrp::GetOptBtn(uint32_t id, cIGZWinBtn **out)
{
	return GetChildAs(id, 0x8810, reinterpret_cast<void **>(out));
}

#pragma code_seg(".text$009C723F")
cIGZString &cGZWinOptGrp::SetCaption(cIGZString const &text)
{
	cIGZChildText *child = 0;
	if (GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
	{
		child->SetText((cIGZString *)&text);
		child->Release();
	}
	return cGZWin::SetCaption(text);
}

#pragma code_seg(".text$009C7622")
void __cdecl OptGrpEnumCall19(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	((cIGZAsWinObj *)object)->Slot19((uint32_t)context);
}

#pragma code_seg(".text$009C7630")
bool cGZWinOptGrp::update_font_flags_label()
{
	if (flags & 1)
	{
		if (!labelFont)
			return false;
		int32_t v = labelFont->GetFontColor();
		set_opt_grp_flag(0x100000, stateColors[0] != v);
		set_opt_grp_flag(0x400000, stateColors[1] != v);
	}
	return true;
}

#pragma code_seg(".text$009C76E9")
bool cGZWinOptGrp::update_label_color()
{
	if (flags & 1)
	{
		cIGZChildText *child = 0;
		if (!GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
			return false;
		if (GetFlag(2))
		{
			if (flags & 0x100000)
				child->SetColor(stateColors[0]);
		}
		else if (flags & 0x400000)
			child->SetColor(stateColors[1]);
		child->Release();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C7686")
bool cGZWinOptGrp::update_font_flags_button()
{
	if (!buttonFont)
		return false;
	int32_t v = buttonFont->GetFontColor();
	set_opt_grp_flag(0x1000000, stateColors[2] != v);
	set_opt_grp_flag(0x2000000, stateColors[3] != v);
	set_opt_grp_flag(0x4000000, stateColors[4] != v);
	return true;
}

#pragma code_seg(".text$009C7768")
void cGZWinOptGrp::update_button_colors()
{
	InvalidateSelfAndParents();
	EnumChildren(0x8810, OptGrpEnumCb7543, &stateColors[0]);
}

#pragma code_seg(".text$009C77BB")
uint32_t cGZWinOptGrp::SetFlag(uint32_t flag, bool value)
{
	uint32_t result = cGZWin::SetFlag(flag, value);
	if (flag == 2)
	{
		EnumChildren(0x8810, OptGrpEnumSetFlag2, &value);
		update_font_flags_label();
		update_label_color();
	}
	return result;
}

#pragma code_seg(".text$009C792F")
bool cGZWinOptGrp::AutoSize()
{
	cRZRect r;
	if (GetMinMaxInfo(r))
		SetSize(r.left, r.top);
	return true;
}

#pragma code_seg(".text$009C83C2")
bool cGZWinOptGrp::GetMinMaxInfo(cRZRect &out)
{
	if (unkE4 == 0)
		return get_min_max_info_auto(&out);
	return get_min_max_info_manual(&out);
}

#pragma code_seg(".text$009C73B1")
bool cGZWinOptGrp::set_opt_grp_flag(uint32_t flag, bool set)
{
	if (set)
		flags |= flag;
	else
		flags &= ~flag;
	switch (flag)
	{
	case 1:
		if (set)
			create_main_caption();
		else
			ChildDelete(GetChildWindowFromID(0x2E3A3E5));
		break;
	case 4:
	case 8:
		InvalidateSelfAndParents();
		break;
	}
	return true;
}

#pragma code_seg(".text$009C7960")
bool cGZWinOptGrp::SetLabelFont(cIGZFont *obj)
{
	if (obj)
		obj->AddRef();
	if (labelFont)
		labelFont->Release();
	labelFont = obj;
	if (flags & 1)
	{
		cIGZChildText *child = 0;
		if (GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
		{
			child->SetFont(labelFont);
			child->Slot5(0, 0);
			child->Release();
		}
	}
	update_font_flags_label();
	update_label_color();
	return true;
}

#pragma code_seg(".text$009C79E9")
bool cGZWinOptGrp::SetBtnFont(cIGZFont *obj)
{
	if (obj)
		obj->AddRef();
	if (buttonFont)
		buttonFont->Release();
	buttonFont = obj;
	EnumChildren(0x8810, (EnumChildrenCallback)OptGrpEnumCall19, obj);
	update_font_flags_button();
	update_button_colors();
	return true;
}

#pragma code_seg(".text$009C81F7")
void cGZWinOptGrp::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t w = right - left;
	int32_t h = bottom - top;
	if (w < 1)
		w = 1;
	if (h < 1)
		h = 1;
	if (w != GetW() || h != GetH())
	{
		if (unkE4 == 0)
			unkE8 = h;
		cRZRect rc;
		if (GetMinMaxInfo(rc))
		{
			if (w < rc.left)
				w = rc.left;
			if (w > rc.right)
				w = rc.right;
			if (h < rc.top)
				h = rc.top;
			if (h > rc.bottom)
				h = rc.bottom;
		}
	}
	cGZWin::SetArea(left, top, left + w, top + h);
	on_layout(w, h);
}

#pragma code_seg()
