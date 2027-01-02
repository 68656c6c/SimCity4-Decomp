#include <string.h>
#include "cSC4WinSnapshotAlbum.h"

// Shows a cursor while it exists. The name is ours.
class cRZAutoCursor_007BCA60
{
public:
	cRZAutoCursor_007BCA60(int cursor);   // 0x00891D9A
	~cRZAutoCursor_007BCA60();            // 0x00891DCA

private:
	int pushed;
};

#pragma intrinsic(memcmp)
#pragma code_seg(".text$007BCA60")
bool cSC4WinSnapshotAlbum::GoToPreviousGraphic()
{
	if (picture != 0)
	{
		cRZAutoCursor_007BCA60 cursor(0xf);
		int index = images.size() - 1;
		if (currentFile.empty() || images.empty())
			return GoToNextGraphic();
		SaveDescriptionOfFile();
		std::list<cRZString>::reverse_iterator image;
		for (image = images.rbegin(); image != images.rend(); ++image)
		{
			cRZString &file = *image;
			--index;
			if (currentFile == file)
			{
				++image;
				break;
			}
		}
		if (image == images.rend())
		{
			if (!images.empty())
			{
				image = images.rbegin();
				index = images.size() - 1;
			}
		}
		if (image != images.rend())
		{
			cRZString &previous = *image;
			set_image_count_text(index, images.size());
			return GoToGraphic(previous);
		}
	}
	return false;
}
