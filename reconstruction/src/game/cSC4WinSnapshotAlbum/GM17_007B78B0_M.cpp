#include "cSC4WinSnapshotAlbum.h"

#pragma code_seg(".text$007B78B0")
void cSC4WinSnapshotAlbum::set_image_count_text()
{
	uint32_t index = 0;
	std::list<cRZString>::iterator image = images.begin();
	while (image != images.end())
	{
		if ((*image).IsEqual(&currentFile, false))
			break;
		++image;
		index++;
	}
	set_image_count_text(index, images.size());
}
#pragma code_seg()
