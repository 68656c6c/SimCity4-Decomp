#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0830")
bool cSC4PoliceSimulator::EndStrike()
{
	if (isOnStrike)
	{
		isOnStrike = false;
		strikeStartDate = 0;
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xa8daf512);
		messageServer->MessagePost(message, false);
		if (message)
			message->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
