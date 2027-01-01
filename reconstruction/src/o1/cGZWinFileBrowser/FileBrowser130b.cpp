// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

std::string __cdecl AddChar(const std::string &s, char c);   // 0x0044D440 (operator+(string, char), game copy)

#pragma code_seg(".text$009A3A23")
bool cGZWinFileBrowser::HandleDriveListClick(uint32_t row)
{
	if (row == selectedDrive)
		return true;
	std::list<DriveListEntry *>::iterator end = driveList.end();
	std::list<DriveListEntry *>::iterator it = driveList.begin();
	for (int32_t i = 0; i <= (int32_t)row; i++, ++it)
	{
		if (it == end)
			break;
		DriveListEntry *entry = *it;
		cRZString directory(AddChar(entry->name, '\\'));
		if (entry->depth == 0)
			currentDirectory = directory;
		else
			currentDirectory.append(directory);
	}
	UpdatePath();
	return true;
}
#pragma code_seg()
