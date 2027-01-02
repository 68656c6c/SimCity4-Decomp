#include "cGZWinListBox.h"
#include "cSC4WinSnapshotAlbum.h"

#pragma code_seg(".text$007BC820")
bool cSC4WinSnapshotAlbum::GoToAlbum(uint32_t index)
{
	if (index < albumDirectories.size())
	{
		SaveDescriptionOfFile();
		if (albumList->GetSelection() != index)
			albumList->SelectItem(index, false);
		currentAlbum = albumDirectories[index];
		RefreshGraphicList(0);
		if (images.size() != 0)
		{
			set_image_count_text(0, images.size());
			SetCurrentFile(images.front(), false);
		}
		else
			set_to_no_image_file(true);
		return true;
	}
	return false;
}
#pragma code_seg()
