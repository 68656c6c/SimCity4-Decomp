#include "cIGZWinTextEdit.h"
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cWinBMPView.h"

#pragma code_seg(".text$007BA780")
bool cSC4WinSnapshotAlbum::GoToGraphic(const cRZString &file)
{
	cRZString path(albumRoot);
	path.append(currentAlbum);
	path.append(file);
	if (cRZFile::FileExists(path))
	{
		currentFile = file;
		path = albumRoot;
		path.append(currentAlbum);
		path.append(currentFile);
		picture->SetBMPFromFile(path);
		currentPath = path;
		if (informationText)
		{
			cRZString information;
			GetInformationOfStandardFile(path, information);
			informationText->SetText(information, false);
		}
		if (descriptionText)
		{
			GetDescriptionOfFile(path, currentDescription);
			descriptionText->SetText(currentDescription, false);
		}
		set_image_count_text();
		return true;
	}
	return false;
}
