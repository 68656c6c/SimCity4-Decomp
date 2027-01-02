#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0210")
bool cSC4PoliceSimulator::CanHandleDispatchType(uint32_t type)
{
	return type == 0;
}
#pragma code_seg()
