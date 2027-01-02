#include "cRZDirectory.h"
#include "cSC4WinSnapshotAlbum.h"

bool RZTouchFile_007BB320(const cIGZString &path, bool truncate);   // 0x00919DC2
extern const char *DAT_00b0dbf0_007BB320;   // format of the directory name
extern const char *DAT_00b0dbd4_007BB320;   // name of the file that marks an album

#pragma code_seg(".text$007BB320")
bool cSC4WinSnapshotAlbum::CreateAlbum(const cRZString &cityName, uint32_t cityID)
{
	if (AlbumExists(cityName, cityID))
		return true;
	cRZString path;
	cRZString directory;
	cRZString marker;
	directory.Sprintf(DAT_00b0dbf0_007BB320, cityName.c_str(), cityID);
	directory += '\\';
	path = albumRoot + directory;
	marker = path;
	marker += DAT_00b0dbd4_007BB320;
	if (cRZDirectory::MakeDirectoryTree(path))
	{
		RZTouchFile_007BB320(marker, false);
		bool changed;
		update_list_of_album_directories(changed, false);
		return true;
	}
	return false;
}
#pragma code_seg()
