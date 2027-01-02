#include "cSC4PathFinder.h"

extern int DAT_00ab20d8[4];   // step in x over each edge
extern int DAT_00ab20e8[4];   // step in z

#pragma code_seg(".text$006D5DF0")
void cSC4PathFinder::ParseTripLocation(uint32_t key, uint8_t &travelType, int16_t &x, int16_t &z)
{
	travelType = (uint8_t)(key >> 16);
	x = (key & 0xff00) >> 8;
	z = (uint16_t)key & 0xff;
	if (key & 0x80000000)
	{
		uint8_t edge = (uint8_t)(key >> 24) & 3;
		x += DAT_00ab20d8[edge];
		z += DAT_00ab20e8[edge];
	}
}
