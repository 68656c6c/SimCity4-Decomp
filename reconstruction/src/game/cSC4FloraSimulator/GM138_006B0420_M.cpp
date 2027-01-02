#include "cSC4FloraSimulator.h"

// The first two fields of mFloraTypeArray.
extern uint32_t *gFloraTypes_00B49044;
extern uint32_t *gFloraTypesEnd_00B49048;

#pragma code_seg(".text$006B0420")
uint32_t cSC4FloraSimulator::GetAllFloraTypes(uint32_t *buffer, uint32_t &count)
{
	uint32_t size = gFloraTypesEnd_00B49048 - gFloraTypes_00B49044;
	if (buffer)
	{
		if (count > size)
			count = size;
		for (uint32_t i = 0; i < count; i++)
			buffer[i] = gFloraTypes_00B49044[i];
	}
	else
	{
		count = size;
	}
	return count;
}
#pragma code_seg()
