#include "cIGZWin.h"
#include "cRZVariant.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$007795A0")
// set_window_department() has the same code. The Mac build has both functions, here 0x007795A0 is the address of both.
void cSC4SubBudgetWindow::set_window_indiv_item(cIGZWin *window, uint32_t id, cISCPropertyHolder *item)
{
	cIGZWin *control = window->GetChildWindowFromIDRecursive(id);
	if (control)
		control->SetParam(0x4bfee088, new cRZVariant(reinterpret_cast<void *>(item)));
}
#pragma code_seg()
