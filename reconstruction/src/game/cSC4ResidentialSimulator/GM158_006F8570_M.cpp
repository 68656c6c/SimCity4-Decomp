#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4ResidentialSimulator.h"

extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$006F8570")
bool cSC4ResidentialSimulator::EndStrike(tDepartmentData &data, uint32_t days)
{
	if (data.isOnStrike)
	{
		data.isOnStrike = false;
		data.strikeStart = 0;
		cIGZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(data.messageType);
		cIGZMessageServer2 *server = DAT_00b43ccc;
		message->SetData2(0);
		message->SetData3(days);
		server->MessagePost(message, false);
		message->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
