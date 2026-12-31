// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"
#include "cGZWinTextEdit.h"

extern const float gFloatMin;   // 0x00A81054
extern const float gFloatMax;   // 0x00A81228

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
	cIGZWinTextEdit *child = get_text_edit();
	if (child)
		return child;
	if (create_text_edit())
		return get_text_edit();
	return 0;
}

#pragma code_seg(".text$009CE973")
void cGZWinCombo::SetFlag(int32_t mask)
{
	if (!(mask & flags))
		SetFlags(flags | mask);
}

#pragma code_seg(".text$009CE9A5")
void cGZWinCombo::SetFlags(int32_t newFlags)
{
	if (newFlags == flags)
		return;
	int32_t changed = flags ^ newFlags;
	flags = newFlags;
	if (changed & 1)
		dirty = true;
}

#pragma code_seg(".text$009CE98B")
void cGZWinCombo::ClearFlag(int32_t mask)
{
	if (mask & flags)
		SetFlags(flags & ~mask);
}

#pragma code_seg(".text$009CEC0B")
void cGZWinCombo::SetFont(cIGZFont *newFont)
{
	if (font)
		font->Release();
	font = newFont;
	if (newFont)
		newFont->AddRef();
	cIGZWinTextEdit *child = get_text_edit();
	if (child)
		child->SetFont(font);
}

#pragma code_seg(".text$009CEAA2")
bool cGZWinCombo::SetFontColor(int32_t index, uint32_t color)
{
	if (index < 0 || index >= 3)
		return false;
	bool changed = fontColors[index] != color;
	fontColors[index] = color;
	if (changed)
	{
		InvalidateSelfAndParents();
		cIGZWinTextEdit *child = get_text_edit();
		if (child)
		{
			uint32_t id;
			switch (index)
			{
			case 0:
				id = 0;
				break;
			case 1:
				id = 2;
				break;
			case 2:
				id = 4;
				break;
			default:
				return false;
			}
			child->SetFontColor(id, color);
		}
	}
	return true;
}

#pragma code_seg(".text$009CEB16")
bool cGZWinCombo::GetFontColor(int32_t index, uint32_t &color) const
{
	uint32_t c = fontColors[index];
	if (c != 0xDEADBEEF)
	{
		color = c;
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
	SetFontColor(index, 0xDEADBEEF);
}

#pragma code_seg(".text$009CEC8A")
bool cGZWinCombo::SetHighlightColor(uint32_t value)
{
	highlightColor = value;
	cIGZWinTextEdit *child = get_text_edit();
	if (child)
		child->SetFontColor(5, highlightColor);
	return true;
}

#pragma code_seg(".text$009CECB8")
bool cGZWinCombo::GetHighlightColor(uint32_t &value) const
{
	uint32_t v = highlightColor;
	if (v != 0xDEADBEEF)
	{
		value = v;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CECD1")
bool cGZWinCombo::SetHighlightFillAlpha(float value)
{
	highlightAlpha = value;
	if (highlightAlpha < gFloatMin)
		highlightAlpha = 0;
	if (highlightAlpha > gFloatMax)
		highlightAlpha = 1;
	return true;
}

#pragma code_seg(".text$009CED04")
bool cGZWinCombo::GetHighlightFillAlpha(float &value) const
{
	value = highlightAlpha;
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
	cIGZWinTextEdit *child = get_text_edit();
	if (child)
	{
		if (value)
			child->SetFlag(1);
		else
			child->ClearFlag(1);
	}
	editable = value;
	return true;
}

#pragma code_seg(".text$009CED12")
bool cGZWinCombo::SetDropDownOutlineColor(uint32_t value)
{
	outlineColor = value;
	return true;
}

#pragma code_seg(".text$009CED1E")
bool cGZWinCombo::GetDropDownOutlineColor(uint32_t &value) const
{
	value = outlineColor;
	return true;
}

#pragma code_seg(".text$009CEA7A")
bool cGZWinCombo::SetComboDownColor(uint32_t value)
{
	arrowColor = value;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CEA94")
bool cGZWinCombo::GetComboDownColor(uint32_t &value) const
{
	value = arrowColor;
	return true;
}

#pragma code_seg(".text$009CEB45")
bool cGZWinCombo::SetBtnGutter(int8_t value)
{
	btnWidth = value;
	layout(GetW(), GetH());
	return true;
}

#pragma code_seg(".text$009CEB79")
bool cGZWinCombo::GetBtnGutter(int8_t &value) const
{
	value = btnWidth;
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
bool cGZWinCombo::GZOnMouseDownL(int32_t x, int32_t z, uint32_t mouseFlags)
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
