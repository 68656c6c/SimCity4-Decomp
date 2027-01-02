// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <vector>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZBuffer.h"
#include "cIGZWinGrid.h"
#include "cRZRect.h"

#pragma code_seg(".text$009A31A2")
cGZWinFileBrowser::~cGZWinFileBrowser()
{
}

#pragma code_seg(".text$009A35F9")
bool cGZWinFileBrowser::ClearFilterList()
{
	std::vector<std::vector<FilterEntry *> > &sets = filterSets;
	int32_t count = sets.size();
	for (int32_t i = 0; i < count; ++i)
	{
		std::vector<FilterEntry *> &set = sets[i];
		for (std::vector<FilterEntry *>::iterator it = set.begin(), end = set.end(); it != end; ++it)
		{
			FilterEntry *e = *it;
			if (e->icon)
				e->icon->Release();
			e->Destroy(1);
		}
	}
	sets.erase(sets.begin(), sets.end());
	currentFilterSet = 0;
	return true;
}

void __cdecl SplitDirectory(const char *path, char (*out)[260], int32_t *count);   // 0x00917D1A (name inferred)
#pragma code_seg(".text$009A2BC4")
bool cGZWinFileBrowser::GoToParentDirectory()
{
	char parts[2][260];
	int32_t count = 2;
	SplitDirectory(currentDirectory.c_str(), parts, &count);
	if (count > 1)
	{
		cRZString parent(parts[1]);
		ChangeDirectory(&parent);
		return true;
	}
	return false;
}

bool __cdecl RZStringEqual(const std::string *a, const std::string *b);   // 0x0043AB70 (name inferred)
#pragma code_seg(".text$009A2CCF")
int32_t cGZWinFileBrowser::GetRowOfEntryByName(cRZString *text)
{
	if (fileGrid && columns[1].visible)
	{
		int32_t column = columns[1].order;
		cRZString cell;
		cRZRect range;
		fileGrid->GetCellUsedRange(range);
		int32_t rows = range.bottom + 1;
		if (rows == 0 || rows == -1)
			rows = 0x400;
		for (int32_t row = 0; row < rows; ++row)
		{
			if (fileGrid->GetCellTextValue(column, row, cell) && RZStringEqual(&cell, text))
				return row;
		}
	}
	return 0;
}

#pragma code_seg()
