// flags: o1
// cGZWinFileBrowser::Slot21 (0x009A5AAB, AddFilter in the Mac build): adds a filter to a filter set.
#include "gzcom.h"
#include "cGZWinFileBrowser.h"

#pragma code_seg(".text$009A5AAB")
bool cGZWinFileBrowser::Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	if (filterIndex >= filterSets.size())
		filterSets.resize(filterIndex + 1);
	if (filterIndex >= filterSetDescriptions.size())
		filterSetDescriptions.resize(filterIndex + 1);
	std::vector<FilterEntry *> &filters = filterSets[filterIndex];
	FilterEntry *entry = new FilterEntry;
	static_cast<cIGZString &>(entry->pattern) = *name;
	entry->icon = reinterpret_cast<cIGZBuffer *>(object);
	entry->value = value;
	if (object)
		object->AddRef();
	filters.push_back(entry);
	layoutDirty = true;
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
