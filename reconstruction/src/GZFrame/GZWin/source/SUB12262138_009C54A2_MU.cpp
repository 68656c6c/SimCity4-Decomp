// flags: o1
// cGZWinSpinner: a size of at least the buttons and, with a number, the gutters and the height of a line.
#include "cGZWinSpinner.h"

#pragma code_seg(".text$009C54A2")
void cGZWinSpinner::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (buttonImage)
	{
		int32_t minWidth, minHeight;
		if (spinnerType == kTypeButtonsOnly)
		{
			minHeight = buttonHeight * 2;
			minWidth = buttonWidth;
		}
		else
		{
			minWidth = buttonWidth + gutterX * 2;
			minHeight = lineHeight + gutterY * 2;
			if (buttonHeight * 2 > minHeight)
				minHeight = buttonHeight * 2;
		}
		if (width < minWidth)
			width = minWidth;
		if (height < minHeight)
			height = minHeight;
	}
	else if (spinnerType == kTypeButtonsOnly)
	{
		int32_t minSize = minButtonWidth;
		if (width < minSize)
			width = minSize;
		if (height < minSize)
			height = minSize;
		buttonHeight = height / 2;
		buttonWidth = width;
	}
	else
	{
		int32_t minHeight = lineHeight + gutterY * 2;
		int32_t minWidth = minButtonWidth + gutterX * 2;
		if (height < minHeight)
			height = minHeight;
		if (width < minWidth)
			width = minWidth;
		buttonWidth = buttonHeight = height / 2;
		if (buttonWidth < minButtonWidth)
			buttonWidth = minButtonWidth;
		else if (buttonWidth > maxButtonWidth)
			buttonWidth = maxButtonWidth;
	}
	cRZRect area(left, top, left + width, top + height);
	const cRZRect *current = GetArea();   // (the call comes before the push of the comparison's argument)
	if (!(*current == area))
	{
		cGZWin::SetArea(left, top, area.right, area.bottom);
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()
