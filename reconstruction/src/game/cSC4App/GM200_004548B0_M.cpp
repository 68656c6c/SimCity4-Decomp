#include "cIGZPersistResourceManager.h"
#include "cISC4RegionalCity.h"
#include "cSC4City.h"
#include "cSC4App.h"
#include "cWinSC4App.h"
#include "SC4MessageIDs.h"

class cRZAutoCursor   // the name is ours
{
public:
	cRZAutoCursor(int cursor);   // 0x00891D9A
	~cRZAutoCursor();            // 0x00891DCA
	bool mPushed;                // the constructor sets it, the destructor restores the cursor only then
};

// 0x20 bytes; only the constructor and the destructor are used here
class cSC4AutoFlushInputMessageQueue
{
public:
	cSC4AutoFlushInputMessageQueue(uint32_t interval);   // 0x005F8630
	~cSC4AutoFlushInputMessageQueue();                   // 0x005F90D0
	char unknown_0x00[0x20];
};

extern cISC4App *DAT_00b43c94;
extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$004548B0")
bool cSC4App::NewCity()
{
	bool created = false;
	if (!mCity)
	{
		cRZAutoCursor cursor(15);
		cSC4AutoFlushInputMessageQueue autoFlush(1000);
		mAppWindow->DestroyCurrentScreen();
		mAppWindow->CreateCityScreen();
		mCity = new cSC4City;
		mCity->AddRef();
		if (mRegionalCity)
			(*mRegionalCity)->SetupCity(mCity);
		PostCityMessage(mCity, kSC4MessagePreCityInit, 1, 0, false);
		mCity->Init();
		PostCityMessage(mCity, kSC4MessagePostAppServicesInit, 0, 0, true);
		PostCityMessage(mCity, kSC4MessagePostCityInit, 1, 0, true);
		PostCityMessage(mCity, kSC4MessagePostAppServicesInitComplete, 0, 0, true);
		PostCityMessage(mCity, kSC4MessagePostCityInitComplete, 0, 0, true);
		cISC4App *app = DAT_00b43c94;
		if (app)
		{
			app->AddRef();
			app->RunMessageServerPump(100, 500, 5000);
			app->RunMessageServer2Pump(100, 500, 5000);
			app->Release();
		}
		if (DAT_00b43ca8)
			DAT_00b43ca8->ForceGarbageCollection();
		created = true;
	}
	return created;
}
#pragma code_seg()
