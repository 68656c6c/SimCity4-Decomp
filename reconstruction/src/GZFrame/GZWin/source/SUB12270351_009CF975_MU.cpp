// flags: o1
// cGZWinCombo: adds one string at an index: 0 is the front, -2 or past the end the back.
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CF975")
bool cGZWinCombo::InsertString(const cIGZString &text, int32_t index)
{
	if (index == 0)
	{
		cRZString line(text);
		strings.push_front(line);
	}
	else if (index < stringCount && index != -2)
	{
		std::list<cRZString>::iterator it = strings.begin();
		for (int32_t i = 0; it != strings.end(); ++it, i++)
		{
			if (i == index)
			{
				{
					cRZString line(text);
					strings.insert(it, line);
				}
				stringCount++;
				stringWidthDirty = true;
				return true;
			}
		}
		return false;
	}
	else
	{
		cRZString line(text);
		strings.push_back(line);
	}
	stringCount++;
	stringWidthDirty = true;
	return true;
}
#pragma code_seg()
