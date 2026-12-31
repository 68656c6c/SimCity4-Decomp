// flags: o1
// cGZWinSpinner: text alignment, the size of the buttons in the image, and flags.
#include "cGZWinSpinner.h"

// lessons: a switch over ranges compiles to an if-chain; a
// `return true` inside one case (others `break`) gives the odd
// shared-tail layout; the interface method SetSpinnerFlag is only a
// thunk in the original (0x009C5943), so its body is a plain member of
// the primary this (set_spinner_flag).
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
		if (spinnerFlags & 0x8000)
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
		if (flag > 2)
		{
			switch (flag)
			{
			case 0x2000:
				if (enabled)
					spinnerFlags &= ~0x4000;
				set_caption_from_value();
				break;
			case 0x4000:
				if (enabled)
					spinnerFlags &= ~0x2000;
				set_caption_from_value();
				break;
			case 0x8000:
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
