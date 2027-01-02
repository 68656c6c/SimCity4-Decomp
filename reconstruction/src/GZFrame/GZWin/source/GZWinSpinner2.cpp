// flags: o1
// cGZWinSpinner: the caption, and the buttons without an image.
#include "cGZWinSpinner.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"

cIGZLanguageManager *RZGetLanguageManager();   // 0x00913D7A
void RZDrawRaisedRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009C4B19")
bool cGZWinSpinner::set_caption_from_value()
{
	if (spinnerFlags & kFlagCaptionFromValue)
	{
		if (spinnerFlags & kFlagNumberString)
		{
			cIGZLanguageManager *languageMgr = RZGetLanguageManager();
			if (languageMgr)
			{
				cIGZLanguageUtility *utility = languageMgr->GetLanguageUtility(0);
				if (utility)
				{
					utility->MakeNumberString(value, caption);
					goto done;
				}
			}
		}
		else if (spinnerFlags & kFlagMoneyString)
		{
			cIGZLanguageManager *languageMgr = RZGetLanguageManager();
			if (languageMgr)
			{
				cIGZLanguageUtility *utility = languageMgr->GetLanguageUtility(0);
				if (utility)
				{
					utility->MakeMoneyString(value, caption, 0);
					goto done;
				}
			}
		}
		caption.Sprintf("%d", value);
	}
done:
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4E36")
void cGZWinSpinner::paint_btns_flat(int32_t x)
{
	cRZRect r;
	r.left = rect24.left + x;
	r.top = rect24.top;
	r.right = buttonWidth + r.left;
	r.bottom = buttonHeight + r.top;
	if (pressedButton == kMouseUpButton && hoverButton == kMouseUpButton)
		RZDrawRaisedRect(member6C, &r, bevelColor, false, 1);
	else
		RZDrawRaisedRect(member6C, &r, bevelColor, true, 1);
	r.top += buttonHeight;
	r.bottom = rect24.bottom;
	if (pressedButton == kMouseDownButton && hoverButton == kMouseDownButton)
		RZDrawRaisedRect(member6C, &r, bevelColor, false, 1);
	else
		RZDrawRaisedRect(member6C, &r, bevelColor, true, 1);
}

#pragma code_seg()
