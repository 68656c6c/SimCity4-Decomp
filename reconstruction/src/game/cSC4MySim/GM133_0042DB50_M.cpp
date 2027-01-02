#include "cSC4MySim.h"

#pragma code_seg(".text$0042DB50")
// what an advice can do to the Sim
void cSC4MySim::DoScriptCommand(int32_t command)
{
	if (mState)
	{
		switch (command)
		{
		case 0x0a57de1f: LeaveCity(); break;
		case 0xea4d269c: Die(); break;
		case 0xaa4934b4: Retire(); break;
		case 0x6a47e79b: FindNewResidence(); break;
		case 0x6a5e6860: QuitJob(); break;
		case 0x6a4a5e9e: IncreaseWealth(); break;
		case 0x6a495f7f: Spawn(); break;
		}
	}
}
#pragma code_seg()
