// flags: o1
// cGZWinOptGrp: setup, and back to the colors of the fonts.
#include "cGZWinOptGrp.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009C74FE")
bool cGZWinOptGrp::ClearFontColor(int32_t index)
{
	if (index >= 0)
	{
		if (index > kFontColorCaptionDisabled)
		{
			if (index <= kFontColorButtonDisabled && btnFont)
				goto buttonColor;
		}
		else if (labelFont)
		{
			SetFontColor(index, labelFont->GetFontColor());
			return true;
		}
	}
	return false;
buttonColor:
	SetFontColor(index, btnFont->GetFontColor());
	return true;
}

#pragma code_seg(".text$009C817E")
bool cGZWinOptGrp::Init()
{
	if (IsInitialized())
		return true;
	if (!check_btn_font())
		return false;
	if (!check_label_font())
		return false;
	if ((optGrpFlags & kFlagCaption) && !create_main_caption())
		return false;
	if (autoFillType == kFillColumns)
		AutoSize();
	else
		on_layout(GetW(), GetH());
	return cGZWin::Init();
}
#pragma code_seg()
