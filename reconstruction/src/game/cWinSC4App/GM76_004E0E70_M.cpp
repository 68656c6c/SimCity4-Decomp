#include "cWinSC4App.h"

#pragma code_seg(".text$004E0E70")
bool cWinSC4App::DestroyCurrentScreen()
{
	if (mScreen)
	{
		ChildDelete(mScreen);
		mScreen.AsPPVoid();   // releases the screen and sets the pointer to 0
		mView3D = 0;
		return true;
	}
	return false;
}
#pragma code_seg()
