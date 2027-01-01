#include "cSC4Aircraft.h"

#pragma code_seg(".text$004FA770")
bool cSC4Aircraft::Init()
{
	isPlayerDriven = false;
	SetAutomataFlag(0x2000, true);
	return cSC4Automaton::Init();
}
#pragma code_seg()
