#include "SC4MessageIDs.h"
#include "cIGZMessageServer2.h"
#include "cISC4OccupantFilter.h"
#include "cISC4OccupantManager.h"
#include "cSC4TrafficNetworkMap.h"

cIGZMessageServer2 *FUN_00602600();   // SL::ATM() in the Mac build, probably the timers for animations; the type stands in for it
extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$004B4000")
bool cSC4TrafficNetworkMap::Shutdown()
{
	if (initialized)
	{
		ClearNetworkTileInfo();
		ClearIntersectionMap();
		ClearTrainJunctionMap();
		ClearUnusableRoadsMap();
		cIGZMessageServer2 *timers = FUN_00602600();
		if (timers)
			timers->RemoveNotification(this, 0xc0);
		cIGZMessageServer2 *server = DAT_00b43ccc;
		if (server)
		{
			server->RemoveNotification(this, kSC4MessageViewZRChange3);
			server->RemoveNotification(this, kSC4MessageViewTChange3);
			server->RemoveNotification(this, kSC4MessageInsertOccupant);
			server->RemoveNotification(this, kSC4MessageNetworkOccupantUsableChange);
			server->RemoveNotification(this, kSC4MessageRemoveOccupant);
			server->RemoveNotification(this, 0x69247dc7);
			server->RemoveNotification(this, kSC4MessagePostCityInit);
			server->RemoveNotification(this, kSC4MessageMouseScrollBegin);
			server->RemoveNotification(this, kSC4MessageMouseScrollEnd);
		}
		view = 0;
		if (networkFilter)
		{
			networkFilter->Release();
			networkFilter = 0;
		}
		if (stoplightFilter)
		{
			stoplightFilter->Release();
			stoplightFilter = 0;
		}
		if (occupantManager)
		{
			occupantManager->Release();
			occupantManager = 0;
		}
		initialized = false;
	}
	return true;
}
#pragma code_seg()
