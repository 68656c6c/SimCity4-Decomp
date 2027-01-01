#include "cSC4View3DWin.h"

#pragma code_seg(".text$007F64F0")
void cSC4View3DWin::SetScrolling(bool on, float angle, float speed)
{
	if (!scrolling && on)
		DoScrollBegin();
	else if (!on && scrolling)
		DoScrollEnd();
	scrolling = on;
	scrollAngle = angle;
	scrollSpeed = speed;
	flag_0x339 = false;
}
#pragma code_seg()
