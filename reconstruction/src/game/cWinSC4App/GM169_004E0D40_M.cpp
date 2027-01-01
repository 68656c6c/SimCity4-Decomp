#include "cWinSC4App.h"

// Only the constructor and the size are used here: the real class has two more bases, at +0xD8 and +0xDC.
class cSC4WinRegionScreen : public cGZWin
{
public:
	cSC4WinRegionScreen();   // 0x007B0C00
	char unknown_0xD8[0x200 - 0xD8];
};

#pragma code_seg(".text$004E0D40")
bool cWinSC4App::CreateRegionScreen()
{
	if (!mScreen)
	{
		mScreen = new cSC4WinRegionScreen;
		ChildAdd(mScreen);
		mScreen->ShowWindow();
		SetFocusTo(mScreen);
		return true;
	}
	return false;
}
#pragma code_seg()
