#include "cIGZFramework.h"
#include "cIGZGraphicSystem.h"
#include "cSC4App.h"
#include "cWinSC4App.h"

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
cIGZFramework *RZGetFramework();           // 0x008793EC

#pragma code_seg(".text$004544C0")
bool cSC4App::Quit()
{
	if (!mQuitting)
	{
		mQuitting = true;
		RZGetGraphicSystem()->Draw();
		RZGetGraphicSystem()->Draw();
		CloseCity();
		mAppWindow->DestroyCurrentScreen();
		RZGetFramework()->Quit(0);
		return true;
	}
	return false;
}
#pragma code_seg()
