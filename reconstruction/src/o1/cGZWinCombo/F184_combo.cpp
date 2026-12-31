// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CEE2C")
#pragma optimize("y", off)
bool cGZWinCombo::RemoveString(const cIGZString &text)
{
	int32_t index;
	if (GetIndexFromString(index, text))
	{
		dirty = true;
		return RemoveString(index);
	}
	return false;
}
#pragma optimize("", on)

#pragma code_seg()
