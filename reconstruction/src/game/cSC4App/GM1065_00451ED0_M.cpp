#include "cIGZMessage2.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4App.h"
#include "SC4MessageIDs.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$00451ED0")
bool cSC4App::DoMessage(cIGZMessage2 *message)
{
	switch (message->GetType())
	{
	case kSC4MessagePreCityShutdown:
	case kSC4MessagePreRegionShutdown:
		mAppState = 0;
		break;
	case 0x231bbf91:
		DoPreferencesChanged(false);
		break;
	case kSC4MessageUnilateralQuit:
		Quit();
		break;
	case 0x0b627ad3:
	case 0x49a780b2:
		LaunchExceptionReportUploader();
		break;
	case kSC4MessagePostRegionInit:
		mAppState = 1;
		break;
	case 0xba44eb51:
		if (DAT_00b43ca8)
			DAT_00b43ca8->ForceGarbageCollection();
		break;
	case kSC4MessageCityObliterationSceneEnded:
		DoCityObliteration();
		break;
	case 0x7a104750:
	case 0xfa0c6390:
		mTimer_0x378.Restart();
		break;
	case kSC4MessagePostCityInitComplete:
		mAppState = 2;
		break;
	}
	return true;
}
#pragma code_seg()
