#include "cIGZPersistResourceManager.h"
#include "cISC4City.h"
#include "cSC4App.h"
#include "SC4MessageIDs.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;
void SC4GamePause(bool, bool, bool, bool, bool);   // 0x005F91C0

#pragma code_seg(".text$00454A60")
bool cSC4App::PartialCloseCity()
{
	bool closed = false;
	if (mCity)
	{
		SC4GamePause(true, false, true, true, true);
		RunMessageServerPump(100, 500, 5000);
		RunMessageServer2Pump(100, 500, 5000);
		PostCityMessage(mCity, kSC4MessagePreCityShutdown, 0, 0, false);
		mCity->Shutdown();
		PostCityMessage(mCity, kSC4MessagePostCityShutdown, 0, 0, true);
		mCity->Release();
		mCity = 0;
		UnregisterCityDBSegment();
		closed = true;
	}
	if (DAT_00b43ca8)
		DAT_00b43ca8->ForceGarbageCollection();
	return closed;
}
#pragma code_seg()
