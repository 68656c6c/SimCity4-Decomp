#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "SC4MessageIDs.h"

extern cISC4City *gCity_00B43CEC;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;
extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006DF8C0")
bool cSC4FirePlaneDispatchSource::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		if (!city)
		{
			city = gCity_00B43CEC;
			city->AddRef();
		}
		if (!messageServer)
		{
			messageServer = gMessageServer_00B43CCC;
			messageServer->AddRef();
			cIGZMessageTarget2 *target = this;
			messageServer->AddNotification(target, kSC4MessageInsertOccupant);
			messageServer->AddNotification(target, kSC4MessageRemoveOccupant);
			messageServer->AddNotification(target, 0xe94671eb);
			messageServer->AddNotification(target, 0x894671f6);
			messageServer->AddNotification(target, 0xe94671ec);
			messageServer->AddNotification(target, 0xe94671ed);
		}
		gDispatchManager_00B43D04->RegisterDispatchSource(this);
	}
	return true;
}
