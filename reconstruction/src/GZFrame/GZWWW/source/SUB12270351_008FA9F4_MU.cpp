// flags: o1
// cGZWinHTML::GZOnCommand: a scroll bar has moved.
#include "cGZWinHTML.h"
#include "cIGZWinScrollbar.h"

#pragma code_seg(".text$008FA9F4")
bool cGZWinHTML::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command == 0x887113a3)
	{
		if (verticalBar && data == verticalBar->AsIGZWin()->GetID())
		{
			int height = layout.r1.Height(); int top = verticalBar->GetValue(); layout.r1.top = top; layout.r1.bottom = top + height;
			InvalidateSelfAndParents();
		}
		else if (horizontalBar && data == horizontalBar->AsIGZWin()->GetID())
		{
			int width = layout.r1.Width(); int left = horizontalBar->GetValue(); layout.r1.left = left; layout.r1.right = left + width;
			InvalidateSelfAndParents();
		}
	}
	return true;
}
#pragma code_seg()
