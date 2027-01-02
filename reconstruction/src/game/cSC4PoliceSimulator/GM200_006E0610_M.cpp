#include "cIGZMessageServer2.h"
#include "cISC4HistoryWarehouse.h"
#include "cRZMessage2Standard.h"
#include "cSC4PoliceSimulator.h"

extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;

#pragma code_seg(".text$006E0610")
void cSC4PoliceSimulator::ProtectionEndOfCycle()
{
	cIGZUnknown *unknown = 0;
	QueryInterface(1, (void **)&unknown);
	cISC4HistoryWarehouse *history = gHistoryWarehouse_00B43DC0;
	history->RecordHistoryData(0x4a11d354, (int32_t)(percentCoverage * 100.0f));
	history->RecordHistoryData(0x4a11d355, (int32_t)averageCoverage);
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(0xa8daf510);
	message->SetVoid1(unknown);
	message->SetIGZUnknown(unknown);
	messageServer->MessagePost(message, false);
	message->Release();
	if (unknown)
		unknown->Release();
}
#pragma code_seg()
