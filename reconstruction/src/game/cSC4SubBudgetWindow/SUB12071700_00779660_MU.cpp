#include "cIGZFont.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinText.h"
#include "cSC4SubBudgetWindow.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$00779660")
int32_t cSC4SubBudgetWindow::add_text(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, const cIGZString &text, uint32_t alignment, uint32_t font, uint8_t red, uint8_t green, uint8_t blue)
{
	cIGZWinText *label = RZGetWinCtrlMgr()->CreateLabel(id, text);
	label->AsIGZWin()->SetID(id);
	label->SetFont(RZGetWinCtrlMgr()->SystemFont(font));
	label->SetTextColor(RZGetGraphicSystem()->ConvertRGBValueToNative(red, green, blue));
	label->FitWindowToText(false, false);
	int32_t width = label->AsIGZWin()->GetW();
	cRZRect area = *label->AsIGZWin()->GetArea();
	label->AsIGZWin()->SetArea(area.right, area.top, 1000, area.bottom);
	if (alignment == 6)
	{
		cIGZWin *sized = label->AsIGZWin();
		cIGZWin *moved = label->AsIGZWin();
		moved->GZWinMoveTo(x - sized->GetW(), y);
	}
	else
	{
		if (alignment == 0)
		{
			label->AsIGZWin()->GZWinMoveTo(x, y);
		}
		else
		{
			if (alignment == 0x63)   // over the whole parent, with the same margin left and right
			{
				cIGZWin *window = label->AsIGZWin();
				window->SetArea(x, y, parent->GetW() - x - x, parent->GetH() - y);
				alignment = 0;
				label->AsIGZWin()->GZWinMoveTo(x, y);
			}
		}
	}
	label->SetAlignment(alignment);
	label->AsIGZWin()->SetFlag(0x800, false);
	label->AsIGZWin()->SetFlag(0x8000, false);
	parent->ChildAdd(label->AsIGZWin());
	label->Release();
	return width;
}
#pragma code_seg()
