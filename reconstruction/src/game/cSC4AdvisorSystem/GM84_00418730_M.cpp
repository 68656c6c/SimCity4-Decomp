#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

#pragma code_seg(".text$00418730")
void __cdecl G84N_00418730()
{
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(0xca5501f2);
	gMessageServer->MessagePost(message, 0);
	message->Release();
}
#pragma code_seg()
