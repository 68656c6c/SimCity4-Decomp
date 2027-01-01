// flags: o1
#include "cGZWinGen.h"

#pragma code_seg(".text$0099A361")
bool cGZWinGen::GZOnMouseDownL(int32_t x, int32_t y, uint32_t)
{
	sizeMode = calc_size_mode(x, y);
	if (sizeMode)
	{
		if (CaptureMouse())
		{
			unknownA0 = x;   // the start of the drag, 0x0099A3A7 measures from here
			unknownA4 = y;
		}
		else
			sizeMode = 0;
	}
	return true;
}
#pragma code_seg()
