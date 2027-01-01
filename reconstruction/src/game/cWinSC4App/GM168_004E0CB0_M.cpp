#include "cWinSC4App.h"

class cSC4WinSplashScreen : public cGZWin, public cIGZMessageTarget2
{
public:
	cSC4WinSplashScreen();   // 0x007BE4E0
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool DoMessage(cIGZMessage2 *msg);
	char unknown_0xDC[0x118 - 0xDC];
};

#pragma code_seg(".text$004E0CB0")
bool cWinSC4App::CreateSplashScreen()
{
	if (!mScreen)
	{
		mScreen = new cSC4WinSplashScreen;
		ChildAdd(mScreen);
		mScreen->ShowWindow();
		SetFocusTo(mScreen);
		return true;
	}
	return false;
}
#pragma code_seg()
