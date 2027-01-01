#include "cWinSC4App.h"

extern const float DAT_00a867ac;   // 1000000.0

#pragma code_seg(".text$004E0910")
bool cWinSC4App::GZPaint()
{
	mFrameCount++;
	uint32_t elapsed = mFrameTimer.GetElapsedTime();
	mFrameRate = DAT_00a867ac / static_cast<float>(elapsed);
	mFrameTimer.Restart();
	return true;
}
#pragma code_seg()
