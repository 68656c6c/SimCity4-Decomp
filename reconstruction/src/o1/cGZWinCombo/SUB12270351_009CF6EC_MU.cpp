// flags: o1
// cGZWinCombo: removes the string at an index.
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CF6EC")
bool cGZWinCombo::RemoveString(int32_t index)
{
	if (index > stringCount - 1)
		return false;
	int32_t i = 0;
	if (index == 0)
	{
		strings.pop_front();
		stringCount--;
		stringWidthDirty = true;
		return true;
	}
	else
	{
		for (std::list<cRZString>::iterator it = strings.begin(); it != strings.end(); ++it)
		{
			if (i == index)
			{
				strings.erase(it);
				stringCount--;
				stringWidthDirty = true;
				return true;
			}
			i++;
		}
		return false;
	}
}
#pragma code_seg()
