// flags: o1
// cGZWinFileBrowser::UpdateFileList (0x009A4EBA, vtable slot 96): reads the current directory, applies the
// file name filters, sorts the entries and fills the rows of the file list.
#include <list>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinBtn.h"
#include "cIGZWinGrid.h"
#include "cRZDirectory.h"
#include "cRZPathParts.h"

bool __cdecl SplitDirectory(const char *path, char (*parts)[260], int32_t *count);                   // 0x00917D1A
bool __cdecl RZWildcardMatchStrings_007CE900(const cRZString &name, const cRZString &pattern, bool caseSensitive);   // 0x00918EE2
bool __cdecl RZGetFileExtension(const cIGZString &path, cIGZString &extension);                      // 0x00918417
extern const char *gRZAllFilesPattern_009A4EBA;   // 0x00B17B08
void __cdecl FitStringIntoWidth_009A3B67(cRZString &str, int32_t maxWidth, cIGZFont *font);   // 0x009A3B67
void __cdecl SortEntries(cGZWinFileBrowser::FileListEntry **first, cGZWinFileBrowser::FileListEntry **last, cGZWinFileBrowser::FileListOrder order);   // 0x009A308D (std::sort)

enum
{
	kEntryParentDirectory = 0xBAA88501,
	kEntryDirectory = 0xBAA88502,
	kEntryFile = 0xBAA88503
};
enum { kShowParentDirectory = 1, kShowDirectories = 4, kShowFiles = 8 };                  // flags of the window
enum { kIconColumn = 0, kNameColumn = 1, kTypeColumn = 2, kGutterColumn = 5 };            // the columns of the file list

#pragma code_seg(".text$009A4EBA")
bool cGZWinFileBrowser::UpdateFileList()
{
	cRZString text;
	std::list<cRZString> directoryNames;
	std::list<cRZString> fileNames;
	FileListEntry *entry;
	std::list<cRZString>::iterator it, end;   // (both name loops use them)
	cRZDirectory directory(currentDirectory, true, false, false);

	fileGrid->ClearSelection();
	fileGrid->ClearAllCells();
	ClearFileList();

	if (IsFlagBitSet(kShowDirectories))
	{
		{
			cRZString filter(gRZAllFilesPattern_009A4EBA);
			directory.SetNewDirectoryEntryFilter(filter, true);
		}
		directory.ReadDirectoryDirectoryEntriesIntoStringList(directoryNames, 0);
		cRZDirectory::AlphabetizeEntryList(directoryNames);

		char parts[2][260];
		int32_t count = 2;
		SplitDirectory(currentDirectory.data(), parts, &count);
		bool isRoot = count <= 1;
		if (!isRoot && IsFlagBitSet(kShowParentDirectory))
		{
			entry = new FileListEntry;
			entry->type = kEntryParentDirectory;
			entry->name = parentDirectoryText;
			entries.push_back(entry);
		}
		if (parentDirectoryButton)
			parentDirectoryButton->AsIGZWin()->SetFlag(2, !isRoot);

		for (it = directoryNames.begin(), end = directoryNames.end(); it != end; ++it)
		{
			const cRZString &name = *it;   // (its address is taken before the allocation)
			entry = new FileListEntry;
			entry->type = kEntryDirectory;
			entry->name = name;
			entries.push_back(entry);
		}
	}

	if (IsFlagBitSet(kShowFiles))
	{
		{
			cRZString filter(gRZAllFilesPattern_009A4EBA);
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.ReadDirectoryFileEntriesIntoStringList(fileNames);

		if (!fileNames.empty())
		{
			for (it = fileNames.begin(), end = fileNames.end(); it != end; ++it)
			{
				if (!filterSets.empty())
				{
					const std::vector<FilterEntry *> &patterns = filterSets[currentFilterSet];
					if (!patterns.empty())
					{
						uint32_t i = 0;
						uint32_t patternCount = patterns.size();
						for (; i < patternCount; ++i)
						{
							if (RZWildcardMatchStrings_007CE900(*it, patterns[i]->pattern, filterCaseSensitive))
								break;
						}
						if (i == patternCount)
							continue;
					}
				}
				cRZPathParts parts(*it);
				entry = new FileListEntry;
				entry->type = kEntryFile;
				entry->name = parts.GetNameAndExtension();
				entry->icon = 0;
				entries.push_back(entry);
			}
		}
	}

	SortEntries(entries.begin(), entries.end(), order);

	columns[kNameColumn].width = fileGrid->AsIGZWin()->GetW() - 2;
	if (entries.size() > fileGrid->AsIGZWin()->GetH() / rowHeight)
		columns[kNameColumn].width -= unknown314;
	if (columns[kIconColumn].visible)
		columns[kNameColumn].width -= columns[kIconColumn].width;
	if (columns[kGutterColumn].visible)
		columns[kNameColumn].width -= columns[kGutterColumn].width;
	if (columns[kTypeColumn].visible)
		columns[kNameColumn].width -= columns[kTypeColumn].width;

	if (columns[kIconColumn].visible)
		fileGrid->SetColumnWidth(columns[kIconColumn].order, 1, columns[kIconColumn].width);
	if (columns[kGutterColumn].visible)
		fileGrid->SetColumnWidth(columns[kGutterColumn].order, 1, columns[kGutterColumn].width);
	if (columns[kNameColumn].visible)
		fileGrid->SetColumnWidth(columns[kNameColumn].order, 1, columns[kNameColumn].width);
	if (columns[kTypeColumn].visible)
		fileGrid->SetColumnWidth(columns[kTypeColumn].order, 1, columns[kTypeColumn].width);

	int32_t row = 0;
	int32_t rowToSelect = 0;
	int32_t found = 0;
	for (std::vector<FileListEntry *>::iterator entryIt = entries.begin(); entryIt != entries.end(); ++entryIt, ++row)
	{
		FileListEntry *entry = *entryIt;
		fileGrid->SetCellFormat(columns[kGutterColumn].order, row, iconField);
		// (each case fills all three columns; the binary shows the shared tails merged)
		switch (entry->type)
		{
		default:
			if (selectionId == 2 && !found)
			{
				if (defaultSelection.empty())
				{
					rowToSelect = row;
					found = 1;
				}
				else
				{
					cRZString name(entry->name);
					cRZString wanted(defaultSelection);
					name.MakeLower();
					wanted.MakeLower();
					if (name == wanted)
					{
						rowToSelect = row;
						found = 1;
					}
				}
			}
			if (columns[kIconColumn].visible)
			{
				if (entry->icon)
					fileGrid->SetCellBitmap(columns[kIconColumn].order, row, entry->icon, true);
				else if (iconBuffers[2])
					fileGrid->SetCellBitmap(columns[kIconColumn].order, row, iconBuffers[2], true);
				fileGrid->SetCellFormat(columns[kIconColumn].order, row, iconField);
			}
			if (columns[kTypeColumn].visible)
			{
				RZGetFileExtension(entry->name, text);
				if (text.size() > 1 && text[0] == '.')
					text.erase(0, 1);
				text.MakeLower();
				if (typeField.font)
					FitStringIntoWidth_009A3B67(text, columns[kTypeColumn].width - 2, typeField.font);
				else
					FitStringIntoWidth_009A3B67(text, columns[kTypeColumn].width - 2, defaultFont);
				fileGrid->SetCellTextValue(columns[kTypeColumn].order, row, text.data(), -1, true, 0);
				fileGrid->SetCellFormat(columns[kTypeColumn].order, row, typeField);
			}
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, nameField.font);
			else
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, defaultFont);
			fileGrid->SetCellTextValue(columns[kNameColumn].order, row, text.data(), -1, true, 0);
			fileGrid->SetCellFormat(columns[kNameColumn].order, row, nameField);
			break;

		case kEntryDirectory:
			if (selectionId == 1 && !found)
			{
				if (defaultSelection.size())
				{
					cRZString name(entry->name);
					cRZString wanted(defaultSelection);
					name.MakeLower();
					wanted.MakeLower();
					if (name == wanted)
					{
						rowToSelect = row;
						found = 1;
					}
				}
				else
				{
					rowToSelect = row;
					found = 1;
				}
			}
			if (columns[kIconColumn].visible)
			{
				if (iconBuffers[1])
					fileGrid->SetCellBitmap(columns[kIconColumn].order, row, iconBuffers[1], true);
				fileGrid->SetCellFormat(columns[kIconColumn].order, row, iconField);
			}
			if (columns[kTypeColumn].visible)
				fileGrid->SetCellFormat(columns[kTypeColumn].order, row, typeField);
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, nameField.font);
			else
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, defaultFont);
			fileGrid->SetCellTextValue(columns[kNameColumn].order, row, text.data(), -1, true, 0);
			fileGrid->SetCellFormat(columns[kNameColumn].order, row, nameField);
			break;

		case kEntryParentDirectory:
			if (columns[kIconColumn].visible)
			{
				if (iconBuffers[0])
					fileGrid->SetCellBitmap(columns[kIconColumn].order, row, iconBuffers[0], true);
				fileGrid->SetCellFormat(columns[kIconColumn].order, row, iconField);
			}
			if (columns[kTypeColumn].visible)
				fileGrid->SetCellFormat(columns[kTypeColumn].order, row, typeField);
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, nameField.font);
			else
				FitStringIntoWidth_009A3B67(text, columns[kNameColumn].width - 2, defaultFont);
			fileGrid->SetCellTextValue(columns[kNameColumn].order, row, text.data(), -1, true, 0);
			fileGrid->SetCellFormat(columns[kNameColumn].order, row, nameField);
			break;
		}
	}

	fileGrid->SetRowHeight(0, entries.size(), rowHeight);
	fileGrid->ScrollToRow(0);
	fileGrid->AddCellToSelection(0, rowToSelect, true);
	fileGrid->Refresh();
	if (!fileGrid->IsCellVisible(0, rowToSelect))
		fileGrid->SetFirstVisibleCell(0, rowToSelect);
	if (!entries.empty())
		HandleSelectionChange(rowToSelect);
	return true;
}
#pragma code_seg()
