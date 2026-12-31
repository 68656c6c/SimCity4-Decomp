// flags: o1
#include "cGZWinTextEdit.h"

#pragma code_seg(".text$009BD1F6")
bool cGZWinTextEdit::GZOnMouseMove(int32_t x, int32_t y, uint32_t flags)
{
	if (editFlags & kFlagEditable)
	{
		if (IsMouseCaptured())
		{
			StartScrollTimer();
			uint32_t line, column;
			GetLineAndColumnFromPosition(line, column, x, y);
			SetInsertionLineAndColumn(line, column);
			MoveInsertionPositionToBeforeReturnIfNecessary();
			uint32_t index = insertion.index;
			if (insertion.selectionEnd != index)
			{
				insertion.selectionEnd = index;
				InvalidateSelfAndParents();
			}
		}
		else
			StopScrollTimer();
	}
	return true;
}

#pragma code_seg()
