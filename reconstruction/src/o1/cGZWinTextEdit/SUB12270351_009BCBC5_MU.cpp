// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZWinScrollbar.h"

#pragma code_seg(".text$009BCBC5")
uint32_t cGZWinTextEdit::CalculateVisibleWidth()
{
	uint32_t barWidth = verticalScrollBar ? verticalScrollBar->AsIGZWin()->GetW() : 0;
	uint32_t margin = gutterX << 1;
	uint32_t w = GetW();
	if (w >= margin + barWidth)
		return w - margin - barWidth;
	return 0;
}

#pragma code_seg(".text$009BCC0E")
uint32_t cGZWinTextEdit::CalculateVisibleHeight()
{
	uint32_t barHeight = horizontalScrollBar ? horizontalScrollBar->AsIGZWin()->GetH() : 0;
	uint32_t margin = gutterY << 1;
	uint32_t h = GetH();
	if (h >= margin + barHeight)
		return h - margin - barHeight;
	return 0;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
