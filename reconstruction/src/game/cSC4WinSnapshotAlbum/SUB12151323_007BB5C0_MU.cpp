#include "cRZDirectory.h"
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

bool RZRemoveDirectory_007BB5C0(const cRZString &path, int recursive);   // 0x0091BF93
extern const char *DAT_00b0dbd8_007BB5C0;   // pattern for the pictures
extern const char *DAT_00b0dbe0_007BB5C0;   // pattern for the files with information about the city
extern const char *DAT_00b0dbe8_007BB5C0;   // pattern for the files with a description
extern const char *DAT_00b0dbd4_007BB5C0;   // name of the file that marks an album

#pragma code_seg(".text$007BB5C0")
bool cSC4WinSnapshotAlbum::DeleteAlbum(uint32_t index)
{
	if (index < albumDirectories.size())
	{
		bool changed;
		cRZString path(albumRoot);
		cRZString marker;
		std::list<cRZString> files;
		cRZDirectory directory(cRZString(), false, false, false);
		path += albumDirectories[index];
		directory.ChangeDirectory(path, false);
		files.clear();
		{
			cRZString filter(DAT_00b0dbd8_007BB5C0);
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.ReadDirectoryFileEntriesIntoStringList(files);
		for (std::list<cRZString>::iterator picture = files.begin(); picture != files.end(); ++picture)
		{
			cRZString &name = *picture;
			cRZString file(path);
			file += name;
			cRZFile::Remove(file);
		}
		files.clear();
		{
			cRZString filter(DAT_00b0dbe0_007BB5C0);
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.ReadDirectoryFileEntriesIntoStringList(files);
		for (std::list<cRZString>::iterator information = files.begin(); information != files.end(); ++information)
		{
			cRZString &name = *information;
			cRZString file(path);
			file += name;
			cRZFile::Remove(file);
		}
		files.clear();
		{
			cRZString filter(DAT_00b0dbe8_007BB5C0);
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.ReadDirectoryFileEntriesIntoStringList(files);
		for (std::list<cRZString>::iterator description = files.begin(); description != files.end(); ++description)
		{
			cRZString &name = *description;
			cRZString file(path);
			file += name;
			cRZFile::Remove(file);
		}
		marker = path;
		marker += DAT_00b0dbd4_007BB5C0;
		cRZFile::Remove(marker);
		files.clear();
		{
			cRZString filter("*.*");
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.ReadDirectoryFileEntriesIntoStringList(files);
		if (files.empty())
			RZRemoveDirectory_007BB5C0(path, 1);
		update_list_of_album_directories(changed, true);
	}
	return false;
}
#pragma code_seg()
