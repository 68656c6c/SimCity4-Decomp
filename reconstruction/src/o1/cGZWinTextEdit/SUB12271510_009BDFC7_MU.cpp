// flags: o1
#include "cGZWinTextEdit.h"

#pragma code_seg(".text$009BDFC7")
bool cGZWinTextEdit::ScrollToStart()
{
	if (firstVisibleLine == 0 && firstVisibleColumn == 0)
		return false;
	firstVisibleLine = 0;
	firstVisibleColumn = 0;
	horizontalScroll = 0;
	SetScrollBarValues(false);
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
