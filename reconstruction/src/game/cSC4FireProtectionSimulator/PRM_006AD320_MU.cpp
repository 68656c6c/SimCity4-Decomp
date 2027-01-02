#include "cIGZMessageServer2.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4PoliceSimulator.h"
#include "cRZMessage2Standard.h"
#include "cSC4FireProtectionSimulator.h"

extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;
extern cISC4PoliceSimulator *gPoliceSimulator_00B43D98;

#pragma code_seg(".text$006AD320")
void cSC4FireProtectionSimulator::ProtectionEndOfCycle()
{
	cISC4HistoryWarehouse *history = gHistoryWarehouse_00B43DC0;
	history->RecordHistoryData(0x2a11d203, (int32_t)(percentCoverage * 100.0f));
	history->RecordHistoryData(0x2a11d204, (int32_t)averageCoverage);
	cISC4PoliceSimulator *policeSimulator = gPoliceSimulator_00B43D98;
	float firePercentage = percentCoverage * 100.0f;
	history->RecordHistoryData(0xaaad4d87, (int32_t)((100.0f * policeSimulator->GetPercentCoverage() + firePercentage) * 0.5f));
	cIGZUnknown *unknown = 0;
	QueryInterface(1, (void **)&unknown);
	cRZMessage2Standard *message = new cRZMessage2Standard;
	message->AddRef();
	message->SetType(0x68f54ce0);
	message->SetVoid1(unknown);
	message->SetIGZUnknown(unknown);
	messageServer->MessagePost(message, false);
	message->Release();
	if (unknown)
		unknown->Release();
}
#pragma code_seg()
