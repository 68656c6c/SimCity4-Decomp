// flags: o1
// cGZWinCombo: takes a new image for the arrow and grows the window to its size where it is smaller.
#include "cGZWinCombo.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009CF122")
#pragma optimize("y", off)
bool cGZWinCombo::SetComboDownArrow(cIGZBuffer *image, const cRZRect *imageArea)
{
	if (arrowImage)
		arrowImage->Release();
	arrowImage = image;
	if (image)
		image->AddRef();
	int32_t newArrowHeight;
	if (arrowImage)
	{
		if (imageArea)
		{
			int32_t left = imageArea->left;
			int32_t imageWidth = imageArea->right - left;
			arrowImageLeft = left;
			arrowImageTop = imageArea->top;
			arrowWidth = imageWidth / 4;
			newArrowHeight = imageArea->bottom - imageArea->top;
		}
		else
		{
			arrowWidth = arrowImage->Width() / 4;
			arrowImageLeft = 0;
			arrowImageTop = 0;
			newArrowHeight = arrowImage->Height();
		}
	}
	else
	{
		arrowImageLeft = 0;
		arrowImageTop = 0;
		arrowWidth = 0x10;
		newArrowHeight = GetH();
	}
	arrowHeight = newArrowHeight;
	// grow the window to the arrow's frame size where it is smaller
	int32_t width = GetW();
	int32_t height = GetH();
	int32_t newWidth = width;
	int32_t newHeight = height;
	if (width < arrowWidth)
		newWidth = arrowWidth;
	if (height < arrowHeight)
		newHeight = arrowHeight;
	SetSize(newWidth, newHeight);
	return true;
}

#pragma optimize("y", on)

#pragma code_seg()
