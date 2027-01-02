#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4AdvisorSystem.h"

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

// Posts the message that DoMessage (0x0041AAC0) answers with the next tick.
#pragma code_seg(".text$00418730")
void cSC4AdvisorSystem::tick_self()
{
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(0xCA5501F2);
	gMessageServer->MessagePost(message, 0);
	message->Release();
}
#pragma code_seg()
