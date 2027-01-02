#include "cIGZWin.h"
#include "cRZAutoRefCount.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cWinBMPView.h"

#pragma code_seg(".text$007BCFC0")
bool cSC4WinSnapshotAlbum::on_button_activated(cIGZWin *window, uint32_t buttonID)
{
	switch (buttonID)
	{
	case 0x4a8cd355:
	case 0x6a8cd222:
	{
		window->GetChildWindowFromIDRecursive(0x0a8cd3ff)->HideWindow();
		cRZAutoRefCount<cIGZWin> smallPart(window->GetChildWindowFromIDRecursive(0x0a8cd3ff));
		smallPart->ChildRemove(picture);
		cRZAutoRefCount<cIGZWin> largePart(window->GetChildWindowFromIDRecursive(0x0a8cd3ef));
		largePart->ChildAdd(picture);
		window->GetChildWindowFromIDRecursive(0x0a8cd3ef)->ShowWindow();
		if (picture)
		{
			picture->SetSizeInOut(false);
			if (picture->shouldFitImageAtSizeIn)
				SetCurrentFile(currentFile, false);
		}
		return true;
	}
	case 0x4a8cd356:
	{
		window->GetChildWindowFromIDRecursive(0x0a8cd3ef)->HideWindow();
		cRZAutoRefCount<cIGZWin> largePart(window->GetChildWindowFromIDRecursive(0x0a8cd3ef));
		largePart->ChildRemove(picture);
		cRZAutoRefCount<cIGZWin> smallPart(window->GetChildWindowFromIDRecursive(0x0a8cd3ff));
		smallPart->ChildAdd(picture);
		window->GetChildWindowFromIDRecursive(0x0a8cd3ff)->ShowWindow();
		if (picture)
		{
			picture->SetSizeInOut(true);
			if (picture->shouldFitImageAtSizeIn)
				SetCurrentFile(currentFile, false);
		}
		return true;
	}
	case 0x6a8cd21f:
		GoToPreviousGraphic();
		return true;
	default:
		return false;
	case 0xaa8cd25d:
		GoToNextGraphic();
		return true;
	case 0x42b7c353:
	case 0xaa8cd14a:
		SaveDescriptionOfFile();
		end_dialog(window, 0x42b7c353);
		return true;
	case 0xaa8cd139:
		DeleteCurrentGraphic();
		return true;
	}
}
#pragma code_seg()
