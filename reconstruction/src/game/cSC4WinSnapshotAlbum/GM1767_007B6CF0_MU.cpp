// cSC4WinSnapshotAlbum::GoToAlbum (007BD200)
#include "cSC4WinSnapshotAlbum.h"

void SC4SanitizeFileName(const cIGZString &name, cIGZString &result);                       // 0x005F9BF0
void SC4LimitStringLength(const cIGZString &source, cIGZString &result, uint32_t length);   // 0x005F8970
extern const char *DAT_00b0dbf0;   // format of the directory name

// Its body stands in front of the caller, so cl knows that it does not keep the address of index.
#pragma code_seg(".text$007B6CF0")
bool cSC4WinSnapshotAlbum::convert_album_directory_name_to_album_index(const cRZString &directory, uint32_t &index)
{
	uint32_t count = albumDirectories.size();
	for (uint32_t i = 0; i < count; ++i)
	{
		if (directory == albumDirectories[i])
		{
			index = i;
			return true;
		}
	}
	index = static_cast<uint32_t>(-1);
	return false;
}

#pragma code_seg(".text$007BD200")
bool cSC4WinSnapshotAlbum::GoToAlbum(const cRZString &cityName, uint32_t cityID, bool create)
{
	cRZString albumName;
	SC4SanitizeFileName(cityName, albumName);
	SC4LimitStringLength(albumName, albumName, 0x30);
	if (!AlbumExists(albumName, cityID))
	{
		if (!create)
			return false;
		CreateAlbum(albumName, cityID);
	}
	if (AlbumExists(albumName, cityID))
	{
		cRZString directory;
		directory.Sprintf(DAT_00b0dbf0, albumName.c_str(), cityID);
		directory += '\\';
		uint32_t index;
		if (convert_album_directory_name_to_album_index(directory, index))
			return GoToAlbum(index);
	}
	return false;
}
#pragma code_seg()
