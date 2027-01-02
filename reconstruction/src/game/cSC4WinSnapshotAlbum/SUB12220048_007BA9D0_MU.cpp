#include <algorithm>
#include "cGZWinListBox.h"
#include "cIGZWin.h"
#include "cIGZWinTextEdit.h"
#include "cRZDirectory.h"
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cWinBMPView.h"

// Shows a cursor while it exists. The name is ours.
class cRZAutoCursor_007BA9D0
{
public:
	cRZAutoCursor_007BA9D0(int cursor);   // 0x00891D9A
	~cRZAutoCursor_007BA9D0();            // 0x00891DCA

private:
	int pushed;
};

struct AlbumNameLess_007BA9D0
{
	AlbumNameLess_007BA9D0() {}
	bool operator()(const cRZString &left, const cRZString &right) const;
};

#pragma code_seg(".text$007BA9D0")
bool cSC4WinSnapshotAlbum::SetCurrentFile(const cRZString &name, bool refresh)
{
	cRZString file(name);
	cRZString path(albumRoot);
	path += currentAlbum;
	path += file;
	if (file.empty() || cRZFile::FileExists(path))
	{
		cRZAutoCursor_007BA9D0 cursor(0xf);
		SaveDescriptionOfFile();
		if (refresh)
		{
			RefreshGraphicList(0);
		}
		if (file.empty())
		{
			if (images.empty())
			{
				return false;
			}
			file = images.front();
			path += file;
		}
		currentFile = file;
		picture->SetBMPFromFile(path);
		currentPath = path;
		if (informationText)
		{
			cRZString information;
			GetInformationOfStandardFile(path, information);
			informationText->SetText(information, false);
		}
		if (descriptionText)
		{
			GetDescriptionOfFile(path, currentDescription);
			descriptionText->SetText(currentDescription, false);
		}
		refresh = !images.empty();
		cIGZWin *child = window->GetChildWindowFromID(0xaa8cd139);
		if (child)
		{
			child->SetFlag(2, refresh);
		}
		if (images.size() > 1)
		{
			if (!browseButtonsEnabled)
			{
				browseButtonsEnabled = true;
				child = window->GetChildWindowFromID(0x6a8cd21f);
				if (child)
				{
					child->SetFlag(2, true);
				}
				child = window->GetChildWindowFromID(0xaa8cd25d);
				if (child)
				{
					child->SetFlag(2, true);
				}
			}
		}
		else
		{
			if (browseButtonsEnabled)
			{
				browseButtonsEnabled = false;
				child = window->GetChildWindowFromID(0x6a8cd21f);
				if (child)
				{
					child->SetFlag(2, false);
				}
				child = window->GetChildWindowFromID(0xaa8cd25d);
				if (child)
				{
					child->SetFlag(2, false);
				}
			}
		}
		return true;
	}
	else
	{
		return false;
	}
}
#pragma code_seg()
#pragma code_seg(".text$007BAEA0")
uint32_t cSC4WinSnapshotAlbum::update_list_of_album_directories(bool &changed, bool needsPictures)
{
	cRZDirectory dir(cRZString(), false, false, false);
	std::list<cRZString> dirs;
	std::vector<cRZString> oldAlbums(albumDirectories);
	cRZString selected;
	int32_t index;
	changed = false;
	albumDirectories.clear();
	if (albumList)
		albumList->RemoveAllStrings();
	dir.ChangeDirectory(albumRoot, false);
	dir.ReadDirectoryDirectoryEntriesIntoStringList(dirs, 4);
	if (!dirs.empty()) {
		dirs.sort(AlbumNameLess_007BA9D0());
		for (std::list<cRZString>::iterator it = dirs.begin(); it != dirs.end(); ++it) {
			cRZString &d = *it;
			cRZString name;
			if (d.size() != 0) {
				char c = d[d.size() - 1];
				if (c != '\\' && c != '/')
					d.push_back('\\');
				if (convert_album_directory_name_to_album_name(d, name) && album_directory_has_album_entries(d, needsPictures)) {
					albumDirectories.push_back(d);
					if (std::find(oldAlbums.begin(), oldAlbums.end(), d) == oldAlbums.end())
						changed = true;
					if (d == currentAlbum)
						selected = name;
					if (albumList)
						albumList->InsertString(&name, -2, 0);
				}
			}
		}
	}
	if (albumDirectories.size() != oldAlbums.size())
		changed = true;
	if (albumList && selected.size() != 0) {
		albumList->Slot50(&index, &selected);
		albumList->SelectItem(index, false);
		albumList->ScrollIntoView(index);
	} else {
		currentAlbum.clear();
		if (albumDirectories.empty()) {
			set_to_no_image_file(true);
		} else {
			currentAlbum = albumDirectories.front();
			set_image_count_text(0, images.size());
			{
				cRZString none;
				SetCurrentFile(none, true);
			}
		}
		if (albumList) {
			albumList->SelectItem(0, false);
			albumList->ScrollIntoView(0);
		}
	}
	return albumDirectories.size();
}
#pragma code_seg()
// The visible body of SetCurrentFile (above) lets cl drop the unused stores of the local file name, as in the original.
#pragma code_seg(".text$007BC120")
bool cSC4WinSnapshotAlbum::SetInitialFile()
{
	if (albumRoot.empty() || albumDirectories.empty())
		return true;
	if (currentAlbum.empty() && albumList)
	{
		int32_t selection = albumList->GetSelection();
		if (selection < 0 || static_cast<uint32_t>(selection) >= albumDirectories.size())
			albumList->SelectItem(0, true);
	}
	cRZString path;
	cRZString file;
	path = albumRoot;
	path += currentAlbum;
	path += currentFile;
	if (images.empty() || currentFile.empty() || !cRZFile::FileExists(path))
	{
		RefreshGraphicList(0);
		if (images.empty())
			return false;
		currentFile = images.front();
	}
	file = currentFile;
	currentFile.clear();
	set_image_count_text(0, images.size());
	return SetCurrentFile(file, false);
}
#pragma code_seg()
