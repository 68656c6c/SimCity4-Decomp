// flags: o1
// cGZWinFileBrowser::CreateNewDirectory (0x009A451A): makes a directory with a name that is not in use yet and shows it in the file list.
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinGrid.h"
#include "cRZDirectory.h"

#pragma code_seg(".text$009A451A")
bool cGZWinFileBrowser::CreateNewDirectory()
{
	cRZString path;
	cRZString name;
	name = newDirectoryName;
	path = currentDirectory;
	path.append(name);
	path.push_back('\\');
	if (cRZDirectory::DoesDirectoryExist(path))
	{
		cRZString format;
		int32_t number = 2;
		format = newDirectoryName;
		format.append(" (%d)");
		name.Sprintf(format.c_str(), number);
		path = currentDirectory + name;
		path.push_back('\\');
		while (cRZDirectory::DoesDirectoryExist(path))
		{
			if (number >= 0x100)
				break;
			number++;
			name.Sprintf(format.c_str(), number);
			path = currentDirectory + name;
			path.push_back('\\');
		}
	}
	if (cRZDirectory::MakeDirectoryTree(path))
	{
		UpdateDirectoryList();
		UpdateFileList();
		if (fileGrid)
		{
			int32_t row = GetRowOfEntryByName(&name);
			fileGrid->ScrollToRow(row);
			if (!fileGrid->IsCellVisible(0, row))
				fileGrid->SetFirstVisibleCell(0, row);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
