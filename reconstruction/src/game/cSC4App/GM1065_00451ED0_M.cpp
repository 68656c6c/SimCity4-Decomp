#include "cIGZMessage2.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4App.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$00451ED0")
bool cSC4App::DoMessage(cIGZMessage2 *message)
{
	switch (message->GetType())
	{
	case 0x26d31ec2:
	case 0x8bb5bb46:
		mAppState = 0;
		break;
	case 0x231bbf91:
		DoPreferencesChanged(false);
		break;
	case 0x29a89b05:
		Quit();
		break;
	case 0x0b627ad3:
	case 0x49a780b2:
		LaunchExceptionReportUploader();
		break;
	case 0xcbb5bb45:
		mAppState = 1;
		break;
	case 0xba44eb51:
		if (DAT_00b43ca8)
			DAT_00b43ca8->ForceGarbageCollection();
		break;
	case 0xea65224e:
		DoCityObliteration();
		break;
	case 0x7a104750:
	case 0xfa0c6390:
		mTimer_0x378.Restart();
		break;
	case 0xea8ae29a:
		mAppState = 2;
		break;
	}
	return true;
}
#pragma code_seg()
