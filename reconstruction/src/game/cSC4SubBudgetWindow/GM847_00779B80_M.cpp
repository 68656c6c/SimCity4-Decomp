#include "cIGZFont.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinText.h"
#include "cSC4SubBudgetWindow.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$00779B80")
int32_t cSC4SubBudgetWindow::add_fixed_text(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, int32_t width, const cRZString &text, uint32_t alignment, uint32_t font, uint8_t red, uint8_t green, uint8_t blue)
{
	cIGZFont *textFont = RZGetWinCtrlMgr()->SystemFont(font);
	cIGZWinText *label = RZGetWinCtrlMgr()->CreateLabel(id, text);
	label->AsIGZWin()->SetID(id);
	label->SetTextColor(RZGetGraphicSystem()->ConvertRGBValueToNative(red, green, blue));
	if (textFont)
	{
		label->SetFont(textFont);
		cIGZWin *window = label->AsIGZWin();
		int32_t height = textFont->GetLineHeight();
		cRZRect area;
		area.top = y;
		area.left = x;
		area.right = x + width;
		area.bottom = height + y;
		window->SetArea(area);
	}
	label->SetAlignment(alignment);
	label->AsIGZWin()->SetFlag(0x800, false);
	label->AsIGZWin()->SetFlag(0x8000, false);
	parent->ChildAdd(label->AsIGZWin());
	label->Release();
	return width;
}
#pragma code_seg()
