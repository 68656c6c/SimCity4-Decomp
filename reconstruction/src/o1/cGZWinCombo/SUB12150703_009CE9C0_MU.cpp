// flags: o1
// cGZWinCombo: window flag 2 also enables or disables the text field and picks the picture of the arrow.
#include "cGZWinCombo.h"
#include "cIGZWinTextEdit.h"

#pragma code_seg(".text$009CE9C0")
uint32_t cGZWinCombo::SetFlag(uint32_t flag, bool value)
{
	if ((flag & 2) && droppedDown)
		return 0;
	uint32_t result = cGZWin::SetFlag(flag, value);
	switch (flag)
	{
	case 2:
	{
		cIGZWinTextEdit *edit = get_text_edit();
		if (value)
		{
			edit->AsIGZWin()->SetFlag(2, true);
			arrowFrameX = arrowWidth + arrowImageLeft;
		}
		else
		{
			edit->AsIGZWin()->SetFlag(2, false);
			arrowFrameX = arrowImageLeft;
		}
		InvalidateSelfAndParents();
		break;
	}
	}
	return result;
}

#pragma code_seg()
