#include "cSC4View3DWin.h"
#include "cWinSC4App.h"

#pragma code_seg(".text$004E0DD0")
bool cWinSC4App::CreateCityScreen()
{
	if (!mScreen)
	{
		mView3D = new cSC4View3DWin;
		mScreen = mView3D;
		ChildAdd(mScreen);
		mScreen->ShowWindow();
		SetFocusTo(mScreen);
		return true;
	}
	return false;
}
#pragma code_seg()
