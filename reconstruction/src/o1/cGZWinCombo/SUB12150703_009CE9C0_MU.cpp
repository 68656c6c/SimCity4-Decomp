// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CE9C0")
uint32_t cGZWinCombo::SetFlag(uint32_t flag, bool value)
{
	if ((flag & 2) && locked)
		return 0;
	uint32_t result = cGZWin::SetFlag(flag, value);
	switch (flag)
	{
	case 2:
	{
		cIGZWinTextEdit *te = get_text_edit();
		if (value) { te->AsIGZWin()->SetFlag(2, true); frameX = frameW + imgLeft; }
		else { te->AsIGZWin()->SetFlag(2, false); frameX = imgLeft; }
		InvalidateSelfAndParents();
		break;
	}
	}
	return result;
}


#pragma optimize("y", on)


#pragma optimize("y", on)


#pragma code_seg()
