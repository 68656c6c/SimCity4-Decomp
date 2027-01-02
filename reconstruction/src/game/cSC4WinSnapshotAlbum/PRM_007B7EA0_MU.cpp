#include "cSC4WinSnapshotAlbum.h"

// The name of an album directory is the name of the city, "--" and its number.
#pragma code_seg(".text$007B7EA0")
bool cSC4WinSnapshotAlbum::convert_album_directory_name_to_album_name(const cRZString &directory, cRZString &name)
{
	if (directory.size() == 0)
		return false;
	std::string::size_type position = directory.find("--", 1);
	if (position <= directory.size() - 3)
	{
		name.assign(directory, 0, position);
		return true;
	}
	else
		return false;
}
#pragma code_seg()
