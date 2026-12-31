// flags: o1
// cGZWinCombo: construction, setup, and access to the strings.
#include "cGZWinCombo.h"
#include "cIGZWinTextEdit.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZFont.h"
#include "cIGZBuffer.h"
#include "cIGZString.h"

#pragma code_seg(".text$009CE7B3")
bool cGZWinCombo::Init()
{
	if (IsInitialized())
		return true;
	cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
	if (ctrlMgr)
	{
		if (!arrowImage)
			SetComboDownArrow(ctrlMgr->SystemBMP(0x68963ED8), 0);
		if (comboDownColor == kColorNotSet)
			SetComboDownColor(ctrlMgr->DefaultColor(0x28963F93));
		if (!font)
			SetFont(ctrlMgr->SystemFont(0x68963C4C));
		if (fontColors[kFontColorDisabled] == kColorNotSet)
			SetFontColor(kFontColorDisabled, ctrlMgr->DefaultColor(0x08963FB9));
		if (fontColors[kFontColorHighlighted] == kColorNotSet)
			SetFontColor(kFontColorHighlighted, ctrlMgr->DefaultColor(0x28963FBC));
		if (highlightColor == kColorNotSet)
			SetHighlightColor(ctrlMgr->DefaultColor(0x88963FB4));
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
void cGZWinCombo::SetFillColor(uint32_t nativeColor)
{
	cGZWin::SetFillColor(nativeColor);
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->AsIGZWin()->SetFillColor(nativeColor);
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
	case 0x9B1552D5:   // return in the text field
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
	const cRZString *entry;
	bool result = get_string_address_from_index(index, entry);
	if (result)
	{
		text.Copy(*entry);
		result = true;
	}
	return result;
}

#pragma code_seg(".text$009CEE5E")
cIGZWinTextEdit *cGZWinCombo::get_text_edit()
{
	cIGZWinTextEdit *edit = 0;
	if (GetChildAs(kTextEditID, 0x231A1C57, reinterpret_cast<void **>(&edit)))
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
		arrowHeight = height;
	arrowX = width - arrowWidth;
	arrowY = (height - arrowHeight) / 2;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->AsIGZWin()->SetSize(arrowX - btnGutter, height);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CF1FB")
bool cGZWinCombo::GetComboDownArrow(cIGZBuffer *&image, cRZRect &imageArea) const
{
	image = arrowImage;
	cRZRect area;
	area.left = arrowImageLeft;
	area.top = arrowImageTop;
	area.right = arrowImageLeft + arrowWidth * 4;
	area.bottom = arrowHeight + arrowImageTop;
	imageArea = area;
	return image != 0;
}

#pragma code_seg(".text$009CF2DD")
bool cGZWinCombo::GetMinMaxInfo(cRZRect &info)
{
	info.left = arrowWidth;
	if (arrowImage)
	{
		info.left = arrowWidth;
		info.top = arrowHeight;
	}
	else
	{
		info.left = 0x10;
		info.top = 8;
	}
	if (get_text_edit())
	{
		info.left += btnGutter + 1;
		int32_t height = info.top;
		if (height < 1)
			height = 1;
		info.top = height;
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
	int32_t count = stringCount;
	if (index <= count - 1)
	{
		std::list<cRZString>::const_iterator it = strings.begin();
		for (int32_t i = 0; i < count; i++)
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
cGZWinCombo::cGZWinCombo(bool editable) : comboFlags(0)
{
	selection = -1;
	highlightFillAlpha = 1.0f;
	droppedDown = false;
	stringCount = 0;
	font = 0;
	highlightColor = kColorNotSet;
	dropDownOutlineColor = 0;
	this->editable = editable;
	arrowImage = 0;
	arrowImageLeft = 0;
	arrowImageTop = 0;
	arrowWidth = 0x10;
	arrowHeight = 8;
	arrowX = 0;
	arrowY = 0;
	arrowFrameX = 0;
	comboDownColor = kColorNotSet;
	btnGutter = 1;
	textGutterX = 3;
	textGutterY = 0;
	stringWidthDirty = false;
	maxStringWidth = 0;
	for (int i = 0; i < kFontColorCount; i++)
		fontColors[i] = kColorNotSet;
	SetFillColor(RZGetWinCtrlMgr()->DefaultColor(0xA8963FB2));
}

#pragma optimize("y", on)

#pragma code_seg(".text$009CF880")
cGZWinCombo::~cGZWinCombo()
{
	Shutdown();
}

#pragma code_seg()

#pragma code_seg()
