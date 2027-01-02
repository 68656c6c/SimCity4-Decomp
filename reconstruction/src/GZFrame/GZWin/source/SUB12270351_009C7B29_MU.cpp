// flags: o1
// cGZWinOptGrp: gives the caption a font of the window control manager if none is set.
#include "cGZWinOptGrp.h"
#include "cIGZFont.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZWinCtrlMgr, 0x22C2EB1F, 0xC2C2EB0F> cWinCtrlMgrPtr;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C7B29")
bool cGZWinOptGrp::check_label_font()
{
	if (labelFont)
		return true;
	cWinCtrlMgrPtr ctrlMgr;
	if (!ctrlMgr)
		return false;
	cIGZFont *font = ctrlMgr->SystemFont(0xC8963C5C);
	if (!font)
		font = ctrlMgr->SystemFont(0x68963C4C);
	if (font)
	{
		int32_t fontColor = font->GetFontColor();
		if (fontColors[kFontColorCaption] == kColorNotSet)
			fontColors[kFontColorCaption] = fontColor;
		if (fontColors[kFontColorCaptionDisabled] == kColorNotSet)
			fontColors[kFontColorCaptionDisabled] = fontColor;
		SetLabelFont(font);
		if (labelFont)
			return true;
	}
	return false;
}
#pragma code_seg()
