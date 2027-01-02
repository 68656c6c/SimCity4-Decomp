// flags: o1
// cGZWinSpinner: text alignment, the size of the buttons in the image, and flags.
#include "cGZWinSpinner.h"

// SetSpinnerFlag (0x009C5943) only passes the call on to set_spinner_flag; its body is in cGZWinPieMenu/TK_thunks_o1.cpp.

// The `return true` inside one case, where the others `break`, gives the program's shared end.
#pragma code_seg(".text$009C4A29")
bool cGZWinSpinner::GetTextAlignment(int32_t &alignment) const
{
	switch (textAlignment)
	{
	case 0:
		alignment = 0;
		break;
	case 1:
		alignment = 1;
		return true;
	case 2:
		alignment = 2;
		break;
	default:
		return false;
	}
	return true;
}

#pragma code_seg(".text$009C4D02")
void cGZWinSpinner::calc_image_area()
{
	if (buttonImage)
	{
		cRZRect r;
		if (spinnerFlags & kFlagImageArea)
			r = buttonImageArea;
		else
			buttonImage->GetBufferArea(r);
		int32_t tp = r.top;
		int32_t l = r.left;
		buttonWidth = (r.right - l) / 4;
		buttonHeight = (r.bottom - tp) / 2;
		imageTop = static_cast<uint16_t>(tp);
		imageLeft = static_cast<uint16_t>(l);
	}
}

#pragma code_seg(".text$009C52A3")
bool cGZWinSpinner::set_spinner_flag(int32_t flag, bool enabled)
{
	if (enabled)
		spinnerFlags |= flag;
	else
		spinnerFlags &= ~flag;
	if (flag > 0)
	{
		if (flag > kFlagFill)
		{
			switch (flag)
			{
			case kFlagNumberString:
				if (enabled)
					spinnerFlags &= ~kFlagMoneyString;
				set_caption_from_value();
				break;
			case kFlagMoneyString:
				if (enabled)
					spinnerFlags &= ~kFlagNumberString;
				set_caption_from_value();
				break;
			case kFlagImageArea:
				calc_image_area();
				requery_area();
				break;
			}
		}
		else
			InvalidateSelfAndParents();
	}
	return true;
}
#pragma code_seg()
