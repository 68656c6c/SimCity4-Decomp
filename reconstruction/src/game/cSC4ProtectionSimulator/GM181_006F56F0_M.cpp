#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cISC4ZoneManager.h"
#include "cSC4ProtectionSimulator.h"
#include "SC4MessageIDs.h"

extern cISC4City *gCity_00B43CEC;

#pragma code_seg(".text$006F56F0")
bool cSC4ProtectionSimulator::ProtectionShutdown()
{
	cISC4DispatchSource *source = this;
	gCity_00B43CEC->GetDispatchManager()->UnregisterDispatchSource(source);
	gCity_00B43CEC->GetOccupantManager()->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(stations));
	if (messageServer)
	{
		messageServer->RemoveNotification(this, kSC4MessageInsertOccupant);
		messageServer->RemoveNotification(this, kSC4MessageRemoveOccupant);
		messageServer->RemoveNotification(this, kSC4MessageBuildingOccupantStateChange);
		messageServer->RemoveNotification(this, 0x8dac3e7);
		messageServer->RemoveNotification(this, 0xe94671eb);
		messageServer->RemoveNotification(this, 0xe94671ec);
		messageServer->RemoveNotification(this, 0xe94671ed);
		messageServer->RemoveNotification(this, 0x894671f6);
		messageServer->RemoveNotification(this, 0xc53d10aa);
		messageServer->Release();
		messageServer = 0;
	}
	cISC4Simulator *simulator = gCity_00B43CEC->GetSimulator();
	if (simulator)
		simulator->RemoveAgent(this);
	if (protectionGrid)
	{
		protectionGrid->Shutdown();
		protectionGrid->Release();
		protectionGrid = 0;
	}
	if (unadjustedGrid)
	{
		unadjustedGrid->Shutdown();
		unadjustedGrid->Release();
		unadjustedGrid = 0;
	}
	if (zoneManager)
	{
		zoneManager->Release();
		zoneManager = 0;
	}
	if (budgetSimulator)
	{
		budgetSimulator->Release();
		budgetSimulator = 0;
	}
	if (city)
	{
		city->Release();
		city = 0;
	}
	return true;
}
#pragma code_seg()
