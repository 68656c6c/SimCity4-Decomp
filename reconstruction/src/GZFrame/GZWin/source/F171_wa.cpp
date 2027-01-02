// flags: o1
#include "cGZWinGen.h"

#pragma code_seg(".text$00999896")
bool cGZWinGen::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command != 0x287259f6)
		return false;
	switch (data)
	{
	case 0x42b7c353:
		kill_self(0x42b7c353);
		break;
	case 0x42b7c356:
		kill_self(0x42b7c356);
		break;
	default:
		return false;
	}
	return true;
}

#pragma code_seg()
