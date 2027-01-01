#include "cIGZMessage2.h"
#include "cWinSC4App.h"

#pragma code_seg(".text$004E0EB0")
bool cWinSC4App::DoMessage(cIGZMessage2 *msg)
{
	uint32_t type = msg->GetType();
	if (type == 0x2a9496c9)
		ProcessCommand(type);
	return true;
}
#pragma code_seg()
