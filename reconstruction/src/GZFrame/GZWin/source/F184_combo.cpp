// flags: o1
// cGZWinCombo: removes the first string that is equal to a text.
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CEE2C")
bool cGZWinCombo::RemoveString(const cIGZString &text)
{
	int32_t index;
	if (GetIndexFromString(index, text))
	{
		stringWidthDirty = true;
		return RemoveString(index);
	}
	return false;
}

#pragma code_seg()
