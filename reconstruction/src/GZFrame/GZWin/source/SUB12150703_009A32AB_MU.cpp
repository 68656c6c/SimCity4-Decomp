// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

#pragma code_seg(".text$009A32AB")
void cGZWinFileBrowser::SelectFirstDrive()
{
	if (!driveList.empty())
	{
		for (std::list<DriveListEntry *>::iterator it = driveList.begin(); it != driveList.end(); ++it)
		{
			DriveListEntry *entry = *it;
			if (entry->type == 0 && entry->name.size() >= 2)
			{
				string184.assign(entry->name.data(), entry->name.data() + 2);
				string184.push_back('\\');
				return;
			}
		}
	}
	string184.FromChar("c:\\");
}
#pragma code_seg()
#pragma code_seg()
