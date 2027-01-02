#include "cIGZWin.h"
#include "cIGZWinMgr.h"
#include "cSC4WinSnapshotAlbum.h"

#pragma code_seg(".text$007B6510")
bool cSC4WinSnapshotAlbum::end_dialog(cIGZWin *dialog, uint32_t buttonID)
{
	if (dialog)
	{
		cIGZWinMgr *manager = dialog->GetWindowManager();
		if (dialog->GetFlag(0x1000))
			manager->GZWinMsgPost(15, reinterpret_cast<uint32_t>(dialog), buttonID);
		manager->PostMessageToTarget(dialog->GetParentWin(), 1, reinterpret_cast<uint32_t>(dialog), 0, 0);
		return true;
	}
	return false;
}
#pragma code_seg()
