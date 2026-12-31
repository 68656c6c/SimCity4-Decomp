// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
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
				dirty = true;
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
	dirty = true;
	return true;
}
#pragma code_seg()
