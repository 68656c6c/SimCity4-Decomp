#include <string>
#include "cRZString.h"

struct sEntry_00510650
{
	int field_0x00[7];
	cRZString name;   // +0x1c
	int field_0x30[15];
};

#pragma code_seg(".text$00510650")
void DestroyRange_00510650(sEntry_00510650 *first, sEntry_00510650 *last)
{
	for (; first != last; ++first)
		first->~sEntry_00510650();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1246_00510650_M.cpp
// replaces-volatile: element destructor with a cRZString member
