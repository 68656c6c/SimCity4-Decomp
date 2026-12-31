// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CF6EC")
bool cGZWinCombo::RemoveString(int32_t index)
{
    if (index > stringCount - 1)
    {
        return false;
    }
    int32_t i = 0;
    if (index == 0)
    {
        strings.pop_front();
        stringCount--;
        dirty = true;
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
                dirty = true;
                return true;
            }
            i++;
        }
        return false;
    }
}
#pragma code_seg()
