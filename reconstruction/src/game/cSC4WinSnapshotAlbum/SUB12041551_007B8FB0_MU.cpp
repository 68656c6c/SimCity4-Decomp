#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

bool RZAnyFileMatches_007B8FB0(const cIGZString &pattern);   // 0x0091B312
extern const char *DAT_00b0dbd4_007B8FB0;   // name of the file that marks an album
extern const char *DAT_00b0dbd8_007B8FB0;   // pattern for the pictures

#pragma code_seg(".text$007B8FB0")
bool cSC4WinSnapshotAlbum::album_directory_has_album_entries(const cRZString &directory, bool needsPictures)
{
	cRZString path(albumRoot);
	cRZString file;
	path += directory;
	file = path;
	file += DAT_00b0dbd4_007B8FB0;
	path += DAT_00b0dbd8_007B8FB0;
	if (cRZFile::FileExists(file))
	{
		if (!needsPictures || RZAnyFileMatches_007B8FB0(path))
			return true;
	}
	return false;
}
#pragma code_seg()
