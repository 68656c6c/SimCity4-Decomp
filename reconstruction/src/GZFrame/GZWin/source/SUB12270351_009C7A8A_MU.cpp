// flags: o1
// cGZWinOptGrp: gives the buttons a font of the window control manager if none is set.
#include "cGZWinOptGrp.h"
#include "cIGZFont.h"
#include "cIGZWinCtrlMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZWinCtrlMgr, 0x22C2EB1F, 0xC2C2EB0F> cWinCtrlMgrPtr;   // ctor 0x007B2480, dtor 0x007B24B0

#pragma code_seg(".text$009C7A8A")
bool cGZWinOptGrp::check_btn_font()
{
	if (btnFont)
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
		if (fontColors[kFontColorButton] == kColorNotSet)
			fontColors[kFontColorButton] = fontColor;
		if (fontColors[kFontColorButtonHover] == kColorNotSet)
			fontColors[kFontColorButtonHover] = fontColor;
		if (fontColors[kFontColorButtonDisabled] == kColorNotSet)
			fontColors[kFontColorButtonDisabled] = fontColor;
		SetBtnFont(font);
		if (btnFont)
			return true;
	}
	return false;
}
#pragma code_seg()
