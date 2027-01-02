#include "cIGZCursor.h"
#include "cIGZFont.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinMgr.h"
#include "cSC4SubBudgetWindow.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$00779CA0")
int32_t cSC4SubBudgetWindow::add_text_button(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, int32_t width, const cRZString &text, int32_t captionStyle, uint32_t font, uint8_t red, uint8_t green, uint8_t blue)
{
	cIGZFont *captionFont = RZGetWinCtrlMgr()->SystemFont(font);
	cIGZWinBtn *button = RZGetWinCtrlMgr()->CreateButton(id, text, 0, 0, 0);
	button->AsIGZWin()->SetID(id);
	button->SetBtnFlag(0x80, true);
	button->SetBtnFlag(0x10, true);
	button->SetBtnFlag(0x20, false);
	button->SetStyle(2, 0, 0);
	button->SetFontColor(0, RZGetGraphicSystem()->ConvertRGBValueToNative(red, green, blue));
	button->SetFontColor(2, RZGetGraphicSystem()->ConvertRGBValueToNative(0, 0, 0));
	if (captionFont)
	{
		button->SetFont(captionFont);
		cIGZWin *window = button->AsIGZWin();
		int32_t height = captionFont->GetLineHeight();
		cRZRect area;
		area.top = y;
		area.left = x;
		area.right = x + width;
		area.bottom = height + y;
		window->SetArea(area);
	}
	button->SetCaptionStyle(captionStyle);
	cIGZCursorManager *cursors = RZGetWinMgr()->GetCursorManager();
	cIGZWin *window = button->AsIGZWin();
	window->SetCursor(cursors->GetCursor(0x11), true);
	button->AsIGZWin()->SetFlag(0x800, false);
	button->AsIGZWin()->SetFlag(0x8000, false);
	parent->ChildAdd(button->AsIGZWin());
	button->Release();
	return width;
}
#pragma code_seg()
