#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7D00")
void cSC4ResidentialSimulator::RecordHistoryData(uint32_t historyID, uint32_t value)
{
	if (messageServer)
	{
		cIGZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(0x89efa536);
		message->SetData1(historyID);
		message->SetData2(value);
		messageServer->MessageSend(message);
		message->Release();
	}
}
#pragma code_seg()
