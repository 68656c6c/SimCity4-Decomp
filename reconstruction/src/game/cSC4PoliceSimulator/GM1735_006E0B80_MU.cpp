#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0B80")
void cSC4PoliceSimulator::DoOccupantChanged(cISC4Occupant *occupant)
{
	cSC4ProtectionSimulator::DoOccupantChanged(occupant);
	if (IsPoliceStation(occupant))
	{
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xa949569a);
		message->SetIGZUnknown(static_cast<cISC4PoliceSimulator *>(this));
		messageServer->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()
