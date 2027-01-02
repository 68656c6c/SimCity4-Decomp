// flags: o1
// cGZWinFileBrowser::UpdateDirectoryList (0x009A4B2E, vtable slot 97): drops the directory rows of
// the drive list, finds the drive of the current directory, inserts one entry per directory of
// the path after it and shows the deepest one in the closed drive list.
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZBuffer.h"
#include "cIGZWinGrid.h"

bool __cdecl SplitDirectory(const char *path, char (*parts)[260], int32_t *count);   // 0x00917D1A
// (0x005F8FE0; its body was visible to the original: the string's end pointer stays in a register
// across the call and the char argument is widened with xor/mov. Integrated elsewhere, not byte-verified here)
inline bool RZIsPathSeparator(char c) { return c == '\\' || c == '/'; }
void __cdecl FitStringIntoWidth_009A3B67(cRZString &str, int32_t maxWidth, cIGZFont *font);   // 0x009A3B67

enum { kPathEntryDirectory = 5 };

#pragma code_seg(".text$009A4B2E")
bool cGZWinFileBrowser::UpdateDirectoryList()
{
	for (std::list<DriveListEntry *>::iterator it = driveList.begin(), end = driveList.end(); it != end; )
	{
		if ((*it)->depth > 0)
		{
			DriveListEntry *entry = *it;
			std::list<DriveListEntry *>::iterator removed = it++;
			delete entry;
			driveList.erase(removed);
		}
		else
			++it;
	}

	selectedDrive = 0;
	driveRowCount = 2;

	DriveListEntry *current = 0;
	for (std::list<DriveListEntry *>::iterator it = driveList.begin(), end = driveList.end(); it != end; )
	{
		cRZString entryDrive((*it)->name.Left(1));
		cRZString currentDrive(currentDirectory.Left(1));
		entryDrive.MakeLower();
		currentDrive.MakeLower();
		if (entryDrive == currentDrive)
		{
			current = *it;
			++it;

			int32_t count = 48;
			char (*parts)[260] = new char[48][260];
			SplitDirectory(currentDirectory.data(), parts, &count);
			for (int32_t i = count - 2; i >= 0; --i)
			{
				cRZString name(parts[i]);
				if (!name.empty() && RZIsPathSeparator(name[name.size() - 1]))
					name.resize(name.size() - 1);
				current = new DriveListEntry;
				current->name = name;
				current->type = kPathEntryDirectory;
				current->icon = iconBuffers[1];
				current->depth = count - i - 1;
				driveList.insert(it, current);
				++driveRowCount;
				++selectedDrive;
			}
			delete[] parts;
			break;
		}
		++it;
		++selectedDrive;
	}

	if (current)
	{
		driveGrid->ClearSelection();
		if (current->icon)
			driveGrid->SetCellBitmap(0, 0, current->icon, true);
		driveGrid->SetCellFormat(0, 0, iconField);
		if (current->icon)
			driveGrid->SetColumnWidth(0, 1, current->icon->Width() + 2);

		cRZString text(current->name);
		int32_t width = driveGrid->AsIGZWin()->GetW() - columns[0].width - 3;
		if (driveField.font)
			FitStringIntoWidth_009A3B67(text, width, driveField.font);
		else
			FitStringIntoWidth_009A3B67(text, width, defaultFont);
		driveGrid->SetCellTextValue(1, 0, text.data(), text.size(), true, 0);
		driveGrid->SetCellFormat(1, 0, driveField);
	}
	return true;
}
#pragma code_seg()
