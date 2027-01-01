#include "cIGZDate.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"
#include "cRZMessage2Standard.h"
#include "cSC4ResidentialSimulator.h"

extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$006F84C0")
bool cSC4ResidentialSimulator::BeginStrike(tDepartmentData &data, cISC4Occupant *occupant)
{
	if (!data.isOnStrike)
	{
		data.isOnStrike = true;
		data.strikeStart = city->GetSimulator()->GetSimDate()->DayNumber();
		cIGZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(data.messageType);
		message->SetVoid1(occupant);
		message->SetIGZUnknown(occupant);
		cIGZMessageServer2 *server = DAT_00b43ccc;
		message->SetData2(1);
		server->MessagePost(message, false);
		message->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
