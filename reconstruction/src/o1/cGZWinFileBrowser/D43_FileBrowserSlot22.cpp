// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinCombo.h"

#pragma code_seg(".text$009A5B6E")
bool cGZWinFileBrowser::AddFilterSetDescription(cIGZString *name, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	if (filterIndex >= filterSets.size())
		filterSets.resize(filterIndex + 1);
	if (filterIndex >= filterSetDescriptions.size())
		filterSetDescriptions.resize(filterIndex + 1);
	static_cast<cIGZString &>(filterSetDescriptions[filterIndex]) = *name;
	if (filterCombo)
		filterCombo->InsertString(*name, filterIndex);
	return true;
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
