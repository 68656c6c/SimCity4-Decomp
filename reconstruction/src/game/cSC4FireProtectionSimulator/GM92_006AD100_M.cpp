#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD100")
bool cSC4FireProtectionSimulator::EndStrike()
{
	if (isOnStrike)
	{
		isOnStrike = false;
		strikeStartDate = 0;
		cRZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(0x68f54ce2);
		messageServer->MessagePost(message, false);
		message->Release();
		return true;
	}
	return false;
}
#pragma code_seg()
