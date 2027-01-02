#include "cIGZWin.h"
#include "cIGZWinMgr.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$00779850")
bool cSC4SubBudgetWindow::end_dialog(cIGZWin *window, uint32_t result)
{
	if (window)
	{
		cIGZWinMgr *manager = window->GetWindowManager();
		if (window->GetFlag(0x1000))
			manager->GZWinMsgPost(0xf, reinterpret_cast<uint32_t>(window), result);
		else
			manager->PostMessageToTarget(window->GetParentWin(), 1, reinterpret_cast<uint32_t>(window), 0, 0);
		return true;
	}
	return false;
}
#pragma code_seg()
