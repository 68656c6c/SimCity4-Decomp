#include "cGZWinListBox.h"
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cSLString.h"

void EnableChildWindow_007BCBB0(cIGZWin *window, uint32_t id, bool enable);   // 0x007B62A0
void GenericNotificationDialog_007BCBB0(const cIGZString &title, const cIGZString &text);   // 0x0078DD80

#pragma code_seg(".text$007BCBB0")
bool cSC4WinSnapshotAlbum::DeleteCurrentGraphic()
{
	if (picture && currentFile.size() != 0)
	{
		cRZString current(currentFile);
		cRZString path(albumRoot);
		path += currentAlbum;
		path += current;
		if (cRZFile::Remove(path))
		{
			cRZString other;
			get_path_for_info_file(path, other);
			cRZFile::Remove(other);
			get_path_for_description_file(path, other);
			cRZFile::Remove(other);
			if (images.size() > 1)
			{
				GoToNextGraphic();
				images.remove(current);
				RefreshGraphicList(0);
				if (images.size() <= 1 && browseButtonsEnabled)
				{
					browseButtonsEnabled = false;
					EnableChildWindow_007BCBB0(window, 0x6a8cd21f, false);
					EnableChildWindow_007BCBB0(window, 0xaa8cd25d, false);
				}
			}
			else
			{
				images.clear();
				set_to_no_image_file(true);
				if (deletesEmptyAlbum && albumList)
					DeleteAlbum(albumList->GetSelection());
			}
			return true;
		}
		else
		{
			cSLString title(0x6a231eaa, 0xaa56dd9d, true);
			cSLString text(0x6a231eaa, 0x4a56ddc0, true);
			GenericNotificationDialog_007BCBB0(title, text);
		}
	}
	return false;
}
#pragma code_seg()
