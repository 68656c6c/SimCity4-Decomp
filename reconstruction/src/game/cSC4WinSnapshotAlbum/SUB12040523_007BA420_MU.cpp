#include "cSC4WinSnapshotAlbum.h"

#pragma code_seg(".text$007BA420")
bool cSC4WinSnapshotAlbum::GetNewTempFileNameForCurrentAlbum(cRZString &path)
{
	cRZString directory(albumRoot + currentAlbum);
	cRZString file;
	if (GetNewTempFileName(directory, file))
	{
		path = directory;
		path.append(file);
		return true;
	}
	return false;
}
#pragma code_seg()
