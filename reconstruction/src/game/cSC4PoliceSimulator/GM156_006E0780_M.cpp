#include "cIGZDate.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Simulator.h"
#include "cRZMessage2Standard.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0780")
bool cSC4PoliceSimulator::BeginStrike(cISC4Occupant *pStation)
{
	if (!isOnStrike)
	{
		isOnStrike = true;
		strikeStartDate = city->GetSimulator()->GetSimDate()->DayNumber();
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xa8daf511);
		message->SetVoid1(pStation);
		message->SetIGZUnknown(pStation);
		messageServer->MessagePost(message, false);
		message->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
