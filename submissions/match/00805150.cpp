#include <string>
#include "cRZString.h"

struct sEntry_00805150
{
	int field_0x00;
	cRZString name;   // +0x04
	int field_0x18;
};

#pragma code_seg(".text$00805150")
void DestroyRange_00805150(sEntry_00805150 *first, sEntry_00805150 *last)
{
	for (; first != last; ++first)
		first->~sEntry_00805150();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/std/GM1543_00805150_MU.cpp
// replaces-volatile: element destructor with a cRZString member
