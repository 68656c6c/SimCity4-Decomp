#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "SC4MessageIDs.h"

extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006AC860")
bool cSC4FirePlaneDispatchSource::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		gCity_00B43CEC->GetDispatchManager()->UnregisterDispatchSource(this);
		gCity_00B43CEC->GetOccupantManager()->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(stations));
		if (messageServer)
		{
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->RemoveNotification(this, 0xe94671eb);
			messageServer->RemoveNotification(this, 0xe94671ec);
			messageServer->RemoveNotification(this, 0xe94671ed);
			messageServer->RemoveNotification(this, 0x894671f6);
			messageServer->Release();
			messageServer = 0;
		}
		if (city)
		{
			city->Release();
			city = 0;
		}
	}
	return true;
}
#pragma code_seg()
