#include "cWinSC4App.h"

class cSC4WinIntroVideoScreen : public cGZWin
{
public:
	cSC4WinIntroVideoScreen();   // 0x0079CED0
	char unknown_0xD8[0x108 - 0xD8];
};

#pragma code_seg(".text$004E0C20")
bool cWinSC4App::CreateIntroVideoScreen()
{
	if (!mScreen)
	{
		mScreen = new cSC4WinIntroVideoScreen;
		ChildAdd(mScreen);
		mScreen->ShowWindow();
		SetFocusTo(mScreen);
		return true;
	}
	return false;
}
#pragma code_seg()
