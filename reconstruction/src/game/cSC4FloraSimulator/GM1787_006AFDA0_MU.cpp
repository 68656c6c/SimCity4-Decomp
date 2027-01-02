#include "cIGZCheatCodeManager.h"
#include "cIGZCommandServer.h"
#include "cIGZMessageServer2.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cISC4WeatherSimulator.h"
#include "cISTETerrain.h"
#include "cSC4FloraSimulator.h"
#include "SC4MessageIDs.h"

extern cIGZCheatCodeManager *gCheatCodeManager_00B43CAC;
extern cIGZCommandServer *gCommandServer_00B43CB0;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;

#pragma code_seg(".text$006AFDA0")
bool cSC4FloraSimulator::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		if (!deadOccupants.empty())
			occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(deadOccupants));
		cIGZCheatCodeManager *cheats = gCheatCodeManager_00B43CAC;
		if (cheats)
		{
			cheats->RemoveNotification2(this, 0x95bdc9c);
			cheats->UnregisterCheatCode(0x95bdc9c);
		}
		if (blockingFilter)
		{
			blockingFilter->Release();
			blockingFilter = 0;
		}
		if (lotManager)
		{
			lotManager->Release();
			lotManager = 0;
		}
		if (terrain)
		{
			terrain->Release();
			terrain = 0;
		}
		if (occupantManager)
		{
			occupantManager->Release();
			occupantManager = 0;
		}
		if (weatherSimulator)
		{
			weatherSimulator->Release();
			weatherSimulator = 0;
		}
		if (simulator)
		{
			simulator->RemoveAgent(this);
			simulator->Release();
			simulator = 0;
		}
		cIGZMessageServer2 *messageServer = gMessageServer_00B43CCC;
		if (messageServer)
		{
			messageServer->RemoveNotification(this, kSC4MessageCityObliterated);
			messageServer->RemoveNotification(this, kSC4MessageCityEstablished);
			messageServer->RemoveNotification(this, 0xc53d10aa);
			messageServer->RemoveNotification(this, kSC4MessageTerrainHeightsChanged);
			messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
			messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
			messageServer->RemoveNotification(this, 0xab99a64b);
			gCommandServer_00B43CB0->UnregisterCommand(0xab99a64b);
		}
	}
	return true;
}
#pragma code_seg()
