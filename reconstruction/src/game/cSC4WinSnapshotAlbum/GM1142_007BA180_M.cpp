#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

bool SC4LoadString_00603040(cIGZString &text, uint32_t group, uint32_t instance, const char *fallback);   // 0x00603040

#pragma code_seg(".text$007BA180")
bool cSC4WinSnapshotAlbum::GetDescriptionOfFile(const cRZString &path, cRZString &description)
{
	cRZString descriptionPath;
	get_path_for_description_file(path, descriptionPath);
	description.clear();
	cRZFile file(descriptionPath);
	if (file.Open(1, 2, 1))
	{
		char buffer[0x200];
		uint32_t byteCount = 0x200;
		while (file.ReadWithCount(buffer, byteCount) && byteCount)
		{
			description.append(buffer, byteCount);
			byteCount = 0x200;
		}
		file.Close();
		return true;
	}
	SC4LoadString_00603040(description, 0x6a231eaa, 0xca56ddf9, 0);
	return false;
}
#pragma code_seg()
