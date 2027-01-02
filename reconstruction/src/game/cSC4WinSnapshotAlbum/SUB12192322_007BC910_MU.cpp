#include "cSC4WinSnapshotAlbum.h"

// Shows a cursor while it exists. The name is ours.
class cRZAutoCursor_007BC910
{
public:
	cRZAutoCursor_007BC910(int cursor);   // 0x00891D9A
	~cRZAutoCursor_007BC910();            // 0x00891DCA

private:
	int pushed;
};

#pragma code_seg(".text$007BC910")
bool cSC4WinSnapshotAlbum::GoToNextGraphic()
{
	if (picture != 0)
	{
		cRZAutoCursor_007BC910 cursor(0xf);
		int index = 0;
		if (currentFile.empty() || images.empty())
		{
			RefreshGraphicList(0);
			if (images.empty())
			{
				set_to_no_image_file(true);
				return false;
			}
			currentFile = images.front();
		}
		SaveDescriptionOfFile();
		std::list<cRZString>::iterator image = images.begin();
		std::list<cRZString>::iterator first = image;
		while (image != images.end())
		{
			cRZString &file = *image;
			++index;
			if (currentFile == file)
			{
				++image;
				break;
			}
			++image;
		}
		if (image == images.end())
		{
			if (!images.empty())
			{
				image = first;
				index = 0;
			}
		}
		if (image != images.end())
		{
			cRZString &next = *image;
			set_image_count_text(index, images.size());
			return GoToGraphic(next);
		}
	}
	return false;
}
#pragma code_seg()
