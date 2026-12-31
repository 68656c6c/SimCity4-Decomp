// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009BFCA5")
void cGZWinTextEdit::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	visibleWidth = CalculateVisibleWidth();
	RecalculateAll();
	SetScrollBarSizes();
	SetScrollBarValues(true);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BE945")
void cGZWinTextEdit::UpdateScrollBarsAndWindowPosition()
{
	if (IsInitialized())
	{
		PutInsertionPositionInView();
		TestForPossibleScrollBarAdditionOrRemoval();
	}
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009BE99F")
void cGZWinTextEdit::ShowWindow()
{
	UpdateScrollBarsAndWindowPosition();
	cGZWin::ShowWindow();
}

#pragma code_seg(".text$009BFDC6")
void cGZWinTextEdit::SetFont(cIGZFont *newFont)
{
	if (newFont != font)
	{
		font = newFont;
		if (IsInitialized())
		{
			RecalculateAll();
			InvalidateSelfAndParents();
		}
	}
}

#pragma code_seg(".text$009BFE03")
void cGZWinTextEdit::SetTextGutterX(uint32_t width)
{
	if (gutterX != width)
	{
		gutterX = width;
		visibleWidth = CalculateVisibleWidth();
		RecalculateAll();
		if (IsInitialized())
			InvalidateSelfAndParents();
	}
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGZWinTextEdit/F140_te2.cpp
