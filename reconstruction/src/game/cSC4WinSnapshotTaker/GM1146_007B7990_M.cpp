#include "cRZDirectory.h"
#include "cSC4WinSnapshotAlbum.h"

extern const char *PTR_s__s_s___u_00b0dbf4;   // format of the path of an album

#pragma code_seg(".text$007B7990")
bool cSC4WinSnapshotAlbum::AlbumExists(const cRZString &cityName, uint32_t cityID)
{
	cRZString path;
	path.Sprintf(PTR_s__s_s___u_00b0dbf4, albumRoot.c_str(), cityName.c_str(), cityID);
	path.push_back('\\');
	return cRZDirectory::DoesDirectoryExist(path);
}
#pragma code_seg()
