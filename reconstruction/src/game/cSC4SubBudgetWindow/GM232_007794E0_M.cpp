#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinSlider.h"
#include "cSC4SubBudgetWindow.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

#pragma code_seg(".text$007794E0")
void cSC4SubBudgetWindow::add_slider(cIGZWin *parent, uint32_t id, uint32_t x, uint32_t y, uint32_t width, int32_t direction, int32_t minValue, int32_t maxValue, int32_t value)
{
	cIGZWinSlider *slider = RZGetWinCtrlMgr()->CreateSlider(id, direction, minValue, maxValue, value);
	slider->AsIGZWin()->SetFlag(0x10000, false);
	slider->AsIGZWin()->SetFlag(4, true);
	slider->AsIGZWin()->SetArea(x, y, width + x, y + 14);
	slider->AsIGZWin()->SetFlag(0x800, false);
	parent->ChildAdd(slider->AsIGZWin());
	slider->Release();
}
#pragma code_seg()
