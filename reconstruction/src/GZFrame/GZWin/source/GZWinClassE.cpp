// flags: o1
// cGZWinCombo: flags, colors, gutters and the other small methods.
#include "cGZWinCombo.h"
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

extern const float gFloatMin;   // 0x00A81054, 0.0f
extern const float gFloatMax;   // 0x00A81228, 1.0f

#pragma code_seg(".text$009CE74A")
bool cGZWinCombo::QueryInterface(uint32_t iid, void **outPtr)
{
	bool found = (iid == 0x412CE496);
	if (found)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinCombo *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009CE781")
cIGZWinTextEdit *cGZWinCombo::GetTextEdit()
{
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		return edit;
	if (create_text_edit())
		return get_text_edit();
	return 0;
}

#pragma code_seg(".text$009CE973")
void cGZWinCombo::SetFlag(int32_t mask)
{
	if (!(mask & comboFlags))
		SetFlags(comboFlags | mask);
}

#pragma code_seg(".text$009CE9A5")
void cGZWinCombo::SetFlags(int32_t newFlags)
{
	if (newFlags == comboFlags)
		return;
	uint32_t changed = comboFlags ^ newFlags;
	comboFlags = newFlags;
	if (changed & kFlagFitWidth)
		stringWidthDirty = true;
}

#pragma code_seg(".text$009CE98B")
void cGZWinCombo::ClearFlag(int32_t mask)
{
	if (mask & comboFlags)
		SetFlags(comboFlags & ~mask);
}

#pragma code_seg(".text$009CEC0B")
void cGZWinCombo::SetFont(cIGZFont *newFont)
{
	if (font)
		font->Release();
	font = newFont;
	if (newFont)
		newFont->AddRef();
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->SetFont(font);
}

#pragma code_seg(".text$009CEAA2")
bool cGZWinCombo::SetFontColor(int32_t index, uint32_t color)
{
	if (index < 0 || index >= kFontColorCount)
		return false;
	bool changed = fontColors[index] != color;
	fontColors[index] = color;
	if (changed)
	{
		InvalidateSelfAndParents();
		cIGZWinTextEdit *edit = get_text_edit();
		if (edit)
		{
			int32_t textColor;
			switch (index)
			{
			case kFontColorNormal:
				textColor = cGZWinTextEdit::kColorText;
				break;
			case kFontColorDisabled:
				textColor = cGZWinTextEdit::kColorDisabled;
				break;
			case kFontColorHighlighted:
				textColor = cGZWinTextEdit::kColorHighlighted;
				break;
			default:
				return false;
			}
			edit->SetFontColor(textColor, color);
		}
	}
	return true;
}

#pragma code_seg(".text$009CEB16")
bool cGZWinCombo::GetFontColor(int32_t index, uint32_t &color) const
{
	uint32_t current = fontColors[index];
	if (current != kColorNotSet)
	{
		color = current;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CEB0B")
uint32_t cGZWinCombo::GetFontColor(int32_t index) const
{
	return fontColors[index];
}

#pragma code_seg(".text$009CEB34")
void cGZWinCombo::ClearFontColor(int32_t index)
{
	SetFontColor(index, kColorNotSet);
}

#pragma code_seg(".text$009CEC8A")
bool cGZWinCombo::SetHighlightColor(uint32_t color)
{
	highlightColor = color;
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
		edit->SetFontColor(cGZWinTextEdit::kColorHighlightedBackground, highlightColor);
	return true;
}

#pragma code_seg(".text$009CECB8")
bool cGZWinCombo::GetHighlightColor(uint32_t &color) const
{
	uint32_t current = highlightColor;
	if (current != kColorNotSet)
	{
		color = current;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CECD1")
bool cGZWinCombo::SetHighlightFillAlpha(float alpha)
{
	highlightFillAlpha = alpha;
	if (highlightFillAlpha < gFloatMin)
		highlightFillAlpha = 0;
	if (highlightFillAlpha > gFloatMax)
		highlightFillAlpha = 1;
	return true;
}

#pragma code_seg(".text$009CED04")
bool cGZWinCombo::GetHighlightFillAlpha(float &alpha) const
{
	alpha = highlightFillAlpha;
	return true;
}

#pragma code_seg(".text$009CEC4A")
bool cGZWinCombo::GetEditable() const
{
	return editable;
}

#pragma code_seg(".text$009CEC4E")
bool cGZWinCombo::SetEditable(bool value)
{
	cIGZWinTextEdit *edit = get_text_edit();
	if (edit)
	{
		if (value)
			edit->SetFlag(cGZWinTextEdit::kFlagEditable);
		else
			edit->ClearFlag(cGZWinTextEdit::kFlagEditable);
	}
	editable = value;
	return true;
}

#pragma code_seg(".text$009CED12")
bool cGZWinCombo::SetDropDownOutlineColor(uint32_t color)
{
	dropDownOutlineColor = color;
	return true;
}

#pragma code_seg(".text$009CED1E")
bool cGZWinCombo::GetDropDownOutlineColor(uint32_t &color) const
{
	color = dropDownOutlineColor;
	return true;
}

#pragma code_seg(".text$009CEA7A")
bool cGZWinCombo::SetComboDownColor(uint32_t color)
{
	comboDownColor = color;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CEA94")
bool cGZWinCombo::GetComboDownColor(uint32_t &color) const
{
	color = comboDownColor;
	return true;
}

#pragma code_seg(".text$009CEB45")
bool cGZWinCombo::SetBtnGutter(int8_t width)
{
	btnGutter = width;
	layout(GetW(), GetH());
	return true;
}

#pragma code_seg(".text$009CEB79")
bool cGZWinCombo::GetBtnGutter(int8_t &width) const
{
	width = btnGutter;
	return true;
}

#pragma code_seg(".text$009CEBF4")
bool cGZWinCombo::GetTextGutters(int8_t &x, int8_t &y) const
{
	x = textGutterX;
	y = textGutterY;
	return true;
}

#pragma code_seg(".text$009CED2C")
bool cGZWinCombo::GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags)
{
	do_drop_down();
	return true;
}

#pragma code_seg(".text$009CF071")
bool cGZWinCombo::send_combo_changed_msg()
{
	SendMsg(notificationTarget, 3, 0xE8711255, GetID(), 0);
	return true;
}
#pragma code_seg()
