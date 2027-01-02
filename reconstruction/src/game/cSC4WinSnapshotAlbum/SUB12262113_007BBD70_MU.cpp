// cSC4WinSnapshotAlbum::RefreshGraphicList: reads the picture files of the
// current album again, sorts them and drops the ones without a known extension.
#include <algorithm>
#include "cGZWinListBox.h"
#include "cIGZWin.h"
#include "cRZDirectory.h"
#include "cSC4WinSnapshotAlbum.h"

struct cGraphicFileLess_007BBD70_007BBD70
{
	cGraphicFileLess_007BBD70_007BBD70() {}
	bool operator()(const cRZString &left, const cRZString &right) const;
};
bool RZGetPathExtension_007BBD70(const cIGZString &path, cIGZString &extension);   // 0x00918417
extern "C" int __cdecl _strnicmp_00A044F0_007BBD70(const char *left, const char *right, unsigned int count);

#pragma code_seg(".text$007BBD70")
bool cSC4WinSnapshotAlbum::RefreshGraphicList(bool *changed)
{
	cIGZWin *win = window;   // read before the first test
	if (!albumRoot.empty() && (!win || win->IsVisible()))
	{
		cRZDirectory directory(cRZString(), false, false, false);
		std::list<cRZString> oldFiles;

		if (currentAlbum.empty())
		{
			if (albumList)
			{
				if (albumList->GetCount() != 0)
					currentAlbum = albumDirectories[albumList->GetSelection()];
				else
				{
					set_to_no_image_file(true);
					return false;
				}
			}
			else
				return false;
		}
		if (changed)
		{
			*changed = false;
			oldFiles = images;
		}
		images.clear();

		cRZString path(albumRoot);
		path += currentAlbum;
		directory.ChangeDirectory(path, false);
		directory.ReadDirectoryFileEntriesIntoStringList(images);
		images.sort(cGraphicFileLess_007BBD70_007BBD70());

		if (images.empty())
		{
			if (albumList)
				DeleteAlbum(albumList->GetSelection());
			set_to_no_image_file(true);
		}
		else
		{
			cRZString extension;
			std::list<cRZString>::iterator file = images.begin();
			while (file != images.end())
			{
				RZGetPathExtension_007BBD70(*file, extension);
				int i = 0, count = imageExtensions.size();
				for (; i < count; i++)
				{
					if (_strnicmp_00A044F0_007BBD70(imageExtensions[i].c_str(), extension.c_str(),
							std::min(imageExtensions[i].size(), extension.size())) == 0)
						break;
				}
				if (i >= count)
					file = images.erase(file);
				else
					++file;
			}
			set_image_count_text();
		}

		if (changed)
		{
			if (oldFiles.size() != images.size())
				*changed = true;
			else
				*changed = (oldFiles == images);   // as in the game: true if nothing changed
		}
		return true;
	}
	return true;
}
#pragma code_seg()
