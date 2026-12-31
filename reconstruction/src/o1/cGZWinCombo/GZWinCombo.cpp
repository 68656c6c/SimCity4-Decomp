// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"
#include "cIGZWinCtrlMgr.h"

#pragma code_seg(".text$009CE7B3")
bool cGZWinCombo::Init()
{
	if (IsInitialized())
		return true;
	cIGZWinCtrlMgr *svc = RZGetWinCtrlMgr();
	if (svc)
	{
		if (!arrowImage)
			SetComboDownArrow(svc->SystemBMP(0x68963ED8), 0);
		if (arrowColor == 0xDEADBEEF)
			SetComboDownColor(svc->DefaultColor(0x28963F93));
		if (!font)
			SetFont(svc->SystemFont(0x68963C4C));
		if (fontColors[1] == 0xDEADBEEF)
			SetFontColor(1, svc->DefaultColor(0x08963FB9));
		if (fontColors[2] == 0xDEADBEEF)
			SetFontColor(2, svc->DefaultColor(0x28963FBC));
		if (highlightColor == 0xDEADBEEF)
			SetHighlightColor(svc->DefaultColor(0x88963FB4));
	}
	if (!font)
		return false;
	create_text_edit();
	SetFlag(2, GetFlag(2));
	SetSelection(selection, false);
	layout(GetW(), GetH());
	return cGZWin::Init();
}

#pragma code_seg(".text$009CE936")
bool cGZWinCombo::Shutdown()
{
	HideWindow();
	if (arrowImage)
	{
		arrowImage->Release();
		arrowImage = 0;
	}
	if (font)
	{
		font->Release();
		font = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009CEA4B")
void cGZWinCombo::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->AsIGZWin()->SetFillColor(color);
}

#pragma code_seg(".text$009CEB87")
bool cGZWinCombo::SetTextGutters(int8_t x, int8_t y)
{
	textGutterX = x;
	textGutterY = y;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
	{
		edit->SetTextGutterX(textGutterX);
		edit->SetTextGutterY(textGutterY);
		SetSize(GetW(), GetH());
	}
	return true;
}

#pragma code_seg(".text$009CED9F")
bool cGZWinCombo::DoMessage(cGZMessage &msg)
{
	switch (msg.type)
	{
	case 0x9B1552D5:
		send_combo_changed_msg();
		break;
	case 0x9B1552D6:
	case 0x9B1552D7:
		if (!editable)
			do_drop_down();
		break;
	default:
		return cGZWin::DoMessage(msg);
	}
	return true;
}

#pragma code_seg(".text$009CEDE5")
bool cGZWinCombo::GetSelection(int32_t &index, cIGZString &text) const
{
	index = selection;
	GetStringFromIndex(selection, text);
	return true;
}

#pragma code_seg(".text$009CEDFF")
bool cGZWinCombo::GetStringFromIndex(int32_t index, cIGZString &text) const
{
	const cRZString *string;
	bool result = get_string_address_from_index(index, string);
	if (result)
	{
		text.Copy(*string);
		result = true;
	}
	return result;
}

#pragma code_seg(".text$009CEE5E")
cIGZWinTextEdit *cGZWinCombo::get_text_edit()
{
	cIGZWinTextEdit *edit = 0;
	if (GetChildAs(0x53430D98, 0x231A1C57, (void **)&edit))
	{
		edit->Release();
		return edit;
	}
	return 0;
}

#pragma code_seg(".text$009CEFF6")
bool cGZWinCombo::layout(int32_t width, int32_t height)
{
	if (!arrowImage)
		frameH = height;
	arrowX = width - frameW;
	arrowY = (height - frameH) / 2;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->AsIGZWin()->SetSize(arrowX - btnWidth, height);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CF1FB")
bool cGZWinCombo::GetComboDownArrow(cIGZBuffer *&image, cRZRect &rect) const
{
	image = arrowImage;
	cRZRect r;
	r.left = imgLeft;
	r.top = imgTop;
	r.right = imgLeft + frameW * 4;
	r.bottom = frameH + imgTop;
	rect = r;
	return image != 0;
}

#pragma code_seg(".text$009CF2DD")
bool cGZWinCombo::GetMinMaxInfo(cRZRect &info)
{
	info.left = frameW;
	if (arrowImage)
	{
		info.left = frameW;
		info.top = frameH;
	}
	else
	{
		info.left = 0x10;
		info.top = 8;
	}
	if (get_text_edit())
	{
		info.left += btnWidth + 1;
		int32_t h = info.top;
		if (h < 1)
			h = 1;
		info.top = h;
	}
	info.right = 0x7FFFFFFF;
	info.bottom = 0x7FFFFFFF;
	return true;
}

#pragma code_seg(".text$009CF343")
bool cGZWinCombo::GetIndexFromString(int32_t &index, const cIGZString &text) const
{
	int32_t i = 0;
	for (std::list<cRZString>::const_iterator it = strings.begin(); it != strings.end(); ++it)
	{
		if (text.IsEqual(&*it, true))
		{
			index = i;
			return true;
		}
		i++;
	}
	return false;
}

#pragma code_seg(".text$009CF38C")
bool cGZWinCombo::get_string_address_from_index(int32_t index, const cRZString *&text) const
{
	int32_t n = stringCount;
	if (index <= n - 1)
	{
		std::list<cRZString>::const_iterator it = strings.begin();
		for (int32_t i = 0; i < n; i++)
		{
			if (i == index)
			{
				text = &*it;
				return true;
			}
			++it;
		}
	}
	return false;
}

#pragma code_seg(".text$009CF772")
#pragma optimize("y", off)
cGZWinCombo::cGZWinCombo(bool ed) : flags(0)
{
	selection = -1;
	highlightAlpha = 1.0f;
	locked = false;
	stringCount = 0;
	font = 0;
	highlightColor = 0xDEADBEEF;
	outlineColor = 0;
	editable = ed;
	arrowImage = 0;
	imgLeft = 0;
	imgTop = 0;
	frameW = 0x10;
	frameH = 8;
	arrowX = 0;
	arrowY = 0;
	frameX = 0;
	arrowColor = 0xDEADBEEF;
	btnWidth = 1;
	textGutterX = 3;
	textGutterY = 0;
	dirty = false;
	textWidth = 0;
	for (int i = 0; i < 3; i++)
		fontColors[i] = 0xDEADBEEF;
	SetFillColor(RZGetWinCtrlMgr()->DefaultColor(0xA8963FB2));
}

#pragma optimize("y", on)

#pragma code_seg(".text$009CF880")
cGZWinCombo::~cGZWinCombo()
{
	Shutdown();
}

#pragma code_seg()
