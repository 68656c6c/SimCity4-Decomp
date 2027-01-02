#include "cIGZVariant.h"
#include "cIGZWin.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$00779600")
// get_window_department() has the same code. The Mac build has both functions, here 0x00779600 is likely the address of both.
cISCPropertyHolder *cSC4SubBudgetWindow::get_window_indiv_item(cIGZWin *window, uint32_t id)
{
	cISCPropertyHolder *item = 0;
	cIGZVariant *parameter;
	cIGZWin *control = window->GetChildWindowFromIDRecursive(id);
	if (control && control->GetParam(0x4bfee088, &parameter))
	{
		if (parameter->GetType() == tagRZVariant::VoidPtr)
			item = static_cast<cISCPropertyHolder *>(parameter->GetValVoidPtr());
		parameter->Release();
	}
	return item;
}
#pragma code_seg()
