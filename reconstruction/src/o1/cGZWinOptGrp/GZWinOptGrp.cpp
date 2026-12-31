// flags: o1
// cGZWinOptGrp: construction, flags, fonts and colors, and access to the buttons.
#include "cGZWinOptGrp.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"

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
	if (backgroundImage)
	{
		backgroundImage->Release();
		backgroundImage = 0;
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
void cGZWinOptGrp::SetAutoFillType(int32_t type, int32_t height)
{
	autoFillType = type;
	autoFillHeight = height > 0 ? height : 1;
}

#pragma code_seg(".text$009C7340")
bool cGZWinOptGrp::GetAutoFillType(int32_t &type, int32_t &height) const
{
	type = autoFillType;
	height = autoFillHeight;
	return true;
}

#pragma code_seg(".text$009C7357")
bool cGZWinOptGrp::SetBackBMP(cIGZBuffer *image)
{
	if (image)
		image->AddRef();
	if (backgroundImage)
		backgroundImage->Release();
	backgroundImage = image;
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
bool cGZWinOptGrp::SetOutlineColors(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
	outlineColorLeft = ConvertNativeToPackedRGB(left);
	outlineColorTop = ConvertNativeToPackedRGB(top);
	outlineColorRight = ConvertNativeToPackedRGB(right);
	outlineColorBottom = ConvertNativeToPackedRGB(bottom);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C7478")
bool cGZWinOptGrp::GetOutlineColors(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom) const
{
	cGZWinOptGrp *window = const_cast<cGZWinOptGrp *>(this);   // cGZWin.h has the conversion without const
	left = window->ConvertPackedRGBToNative(outlineColorLeft);
	top = window->ConvertPackedRGBToNative(outlineColorTop);
	right = window->ConvertPackedRGBToNative(outlineColorRight);
	bottom = window->ConvertPackedRGBToNative(outlineColorBottom);
	return true;
}

#pragma code_seg(".text$009C74DD")
bool cGZWinOptGrp::GetFontColor(int32_t index, uint32_t &color) const
{
	if (index < kFontColorCount && fontColors[index] != kColorNotSet)
	{
		color = fontColors[index];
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
bool cGZWinOptGrp::SetOptGrpFlag(int32_t flag, bool enabled)
{
	return set_opt_grp_flag(flag, enabled);
}

#pragma code_seg(".text$009C7A3B")
bool cGZWinOptGrp::SetFontColor(int32_t index, uint32_t color)
{
	fontColors[index] = color;
	if (index >= 0)
	{
		if (index > kFontColorCaptionDisabled)
		{
			if (index <= kFontColorButtonDisabled)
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
	: btnCLSID(0), autoFillType(kFillColumns), outlineColorLeft(0), outlineColorTop(0), outlineColorRight(0), outlineColorBottom(0), value(0), backgroundImage(0), labelFont(0), btnFont(0)
{
	optGrpFlags = kFlagCaption | kFlagButtonLabels | kFlagOutline;
	autoFillHeight = 0x80;
	gutterX = 4;
	gutterY = 4;
	for (int i = 0; i < kFontColorCount; i++)
		fontColors[i] = kColorNotSet;
}

#pragma code_seg(".text$009C7DFF")
cIGZUnknown *CreateClassA1336CC1()
{
	return static_cast<cIGZWinOptGrp *>(new cGZWinOptGrp());
}

#pragma code_seg(".text$009C710F")
bool cGZWinOptGrp::enumfunc_enable(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	static_cast<cIGZWinBtn *>(object)->AsIGZWin()->SetFlag(2, *static_cast<bool *>(context));
	return true;
}

#pragma code_seg(".text$009C712F")
bool cGZWinOptGrp::OptBtnDelete(uint32_t id)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		ChildDelete(win);
		if (value == id)
			value = 0;
		InvalidateParentChain();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C717D")
bool cGZWinOptGrp::OptBtnMoveTo(uint32_t id, int32_t x, int32_t y)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->GZWinMoveTo(x, y);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71BE")
bool cGZWinOptGrp::OptBtnSize(uint32_t id, int32_t width, int32_t height)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->SetSize(width, height);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71FF")
bool cGZWinOptGrp::GetOptBtn(uint32_t id, cIGZWinBtn **button)
{
	return GetChildAs(id, 0x8810, reinterpret_cast<void **>(button));
}

#pragma code_seg(".text$009C723F")
cIGZString &cGZWinOptGrp::SetCaption(const cIGZString &text)
{
	cIGZWinText *child = 0;
	if (GetChildAs(kCaptionID, 0x212CDC1F, reinterpret_cast<void **>(&child)))
	{
		child->SetCaption(text);
		child->Release();
	}
	return cGZWin::SetCaption(text);
}

#pragma code_seg(".text$009C7622")
bool cGZWinOptGrp::enumfunc_btnfont(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	return static_cast<cIGZWinBtn *>(object)->SetFont(static_cast<cIGZFont *>(context));
}

#pragma code_seg(".text$009C7630")
bool cGZWinOptGrp::update_font_flags_label()
{
	if (optGrpFlags & kFlagCaption)
	{
		if (!labelFont)
			return false;
		int32_t fontColor = labelFont->GetFontColor();
		set_opt_grp_flag(kFlagCaptionColor, fontColors[kFontColorCaption] != fontColor);
		set_opt_grp_flag(kFlagCaptionDisabledColor, fontColors[kFontColorCaptionDisabled] != fontColor);
	}
	return true;
}

#pragma code_seg(".text$009C76E9")
bool cGZWinOptGrp::update_label_color()
{
	if (optGrpFlags & kFlagCaption)
	{
		cIGZWinText *child = 0;
		if (!GetChildAs(kCaptionID, 0x212CDC1F, reinterpret_cast<void **>(&child)))
			return false;
		if (GetFlag(2))
		{
			if (optGrpFlags & kFlagCaptionColor)
				child->SetTextColor(fontColors[kFontColorCaption]);
		}
		else if (optGrpFlags & kFlagCaptionDisabledColor)
			child->SetTextColor(fontColors[kFontColorCaptionDisabled]);
		child->Release();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C7686")
bool cGZWinOptGrp::update_font_flags_button()
{
	if (!btnFont)
		return false;
	int32_t fontColor = btnFont->GetFontColor();
	set_opt_grp_flag(kFlagButtonColor, fontColors[kFontColorButton] != fontColor);
	set_opt_grp_flag(kFlagButtonHoverColor, fontColors[kFontColorButtonHover] != fontColor);
	set_opt_grp_flag(kFlagButtonDisabledColor, fontColors[kFontColorButtonDisabled] != fontColor);
	return true;
}

#pragma code_seg(".text$009C7768")
void cGZWinOptGrp::update_button_colors()
{
	InvalidateSelfAndParents();
	EnumChildren(0x8810, cGZWinOptGrp::enumfunc_btncolors, fontColors);
}

#pragma code_seg(".text$009C77BB")
uint32_t cGZWinOptGrp::SetFlag(uint32_t flag, bool value)
{
	uint32_t result = cGZWin::SetFlag(flag, value);
	if (flag == 2)
	{
		EnumChildren(0x8810, cGZWinOptGrp::enumfunc_enable, &value);
		update_font_flags_label();
		update_label_color();
	}
	return result;
}

#pragma code_seg(".text$009C792F")
bool cGZWinOptGrp::AutoSize()
{
	cRZRect info;
	if (GetMinMaxInfo(info))
		SetSize(info.left, info.top);
	return true;
}

#pragma code_seg(".text$009C83C2")
bool cGZWinOptGrp::GetMinMaxInfo(cRZRect &info)
{
	if (autoFillType == kFillColumns)
		return get_min_max_info_auto(info);
	return get_min_max_info_manual(info);
}

#pragma code_seg(".text$009C73B1")
bool cGZWinOptGrp::set_opt_grp_flag(int32_t flag, bool enabled)
{
	if (enabled)
		optGrpFlags |= flag;
	else
		optGrpFlags &= ~flag;
	switch (flag)
	{
	case kFlagCaption:
		if (enabled)
			create_main_caption();
		else
			ChildDelete(GetChildWindowFromID(kCaptionID));
		break;
	case kFlagFill:
	case kFlagOutline:
		InvalidateSelfAndParents();
		break;
	}
	return true;
}

#pragma code_seg(".text$009C7960")
bool cGZWinOptGrp::SetLabelFont(cIGZFont *font)
{
	if (font)
		font->AddRef();
	if (labelFont)
		labelFont->Release();
	labelFont = font;
	if (optGrpFlags & kFlagCaption)
	{
		cIGZWinText *child = 0;
		if (GetChildAs(kCaptionID, 0x212CDC1F, reinterpret_cast<void **>(&child)))
		{
			child->SetFont(labelFont);
			child->FitWindowToText(false, false);
			child->Release();
		}
	}
	update_font_flags_label();
	update_label_color();
	return true;
}

#pragma code_seg(".text$009C79E9")
bool cGZWinOptGrp::SetBtnFont(cIGZFont *font)
{
	if (font)
		font->AddRef();
	if (btnFont)
		btnFont->Release();
	btnFont = font;
	EnumChildren(0x8810, cGZWinOptGrp::enumfunc_btnfont, font);
	update_font_flags_button();
	update_button_colors();
	return true;
}

#pragma code_seg(".text$009C81F7")
void cGZWinOptGrp::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (width < 1)
		width = 1;
	if (height < 1)
		height = 1;
	if (width != GetW() || height != GetH())
	{
		if (autoFillType == kFillColumns)
			autoFillHeight = height;
		cRZRect limits;
		if (GetMinMaxInfo(limits))
		{
			if (width < limits.left)
				width = limits.left;
			if (width > limits.right)
				width = limits.right;
			if (height < limits.top)
				height = limits.top;
			if (height > limits.bottom)
				height = limits.bottom;
		}
	}
	cGZWin::SetArea(left, top, left + width, top + height);
	on_layout(width, height);
}

#pragma code_seg()
