// flags: o1
// cGZWinFileBrowser::Slot18 (0x009A43A5): fills the selection record and refreshes the path from the file name edit field.
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinTextEdit.h"

#pragma code_seg(".text$009A43A5")
bool cGZWinFileBrowser::Slot18(Selection *out)
{
	out->type = selected.type;
	out->filterValue = selected.filterValue;
	out->path = &selected.path;
	out->directory = &selected.directory;
	out->name = &selected.name;
	if (nameEdit)
	{
		cRZString text;
		nameEdit->GetText(text);
		if (selected.type == 2)
		{
			selected.name = text;
			selected.path = selected.directory;
			selected.path.append(selected.name);
		}
		else if (!text.empty())
		{
			selected.name = text;
			selected.path = selected.directory;
			selected.path.append(selected.name);
			out->type = 2;
		}
	}
	return true;
}
#pragma code_seg()
