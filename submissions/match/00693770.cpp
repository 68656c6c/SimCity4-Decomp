#include <string>
#include "cRZString.h"

struct sEntry_00693770
{
	int field_0x00;
	cRZString name;   // +0x04
	int field_0x18[4];
};

#pragma code_seg(".text$00693770")
void DestroyRange_00693770(sEntry_00693770 *first, sEntry_00693770 *last)
{
	for (; first != last; ++first)
		first->~sEntry_00693770();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1246_00693770_M.cpp
// replaces-volatile: element destructor with a cRZString member
