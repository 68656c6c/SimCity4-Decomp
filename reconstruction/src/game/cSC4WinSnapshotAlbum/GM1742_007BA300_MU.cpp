#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

#pragma code_seg(".text$007BA300")
bool cSC4WinSnapshotAlbum::SaveDescriptionOfFile(const cRZString &path, const cRZString &description)
{
	cRZString descriptionPath;
	get_path_for_description_file(path, descriptionPath);
	if (description.size())
	{
		cRZFile file(descriptionPath);
		if (file.Open(2, 3, 1))
		{
			file.SetLength(0);
			file.SeekToPosition(0);
			file.Write(description.begin(), description.size());
			file.Close();
		}
		else
			return false;
	}
	else
		cRZFile::Remove(descriptionPath);
	return true;
}
#pragma code_seg()
