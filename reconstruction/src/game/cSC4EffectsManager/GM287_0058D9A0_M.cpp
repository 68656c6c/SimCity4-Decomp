#include "cSC4EffectsManager.h"
#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"

extern cIGZMessageServer2 *g_287q;

#pragma code_seg(".text$0058D9A0")
// Called by effectsTimer: the manager gets the message in DoMessage() and calls DoEffectsTick().
void EffectsTickCallback(void *)
{
	cIGZMessageServer2 *server = g_287q;
	if (server)
	{
		cRZMessage2Standard *message = new cRZMessage2Standard;
		message->SetType(0x697d01ed);
		server->MessagePost(message, false);
	}
}
#pragma code_seg()
