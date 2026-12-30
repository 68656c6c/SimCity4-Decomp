#include <string>
#include "cRZString.h"

struct sEntry_0076CA20
{
	int field_0x00[6];
	cRZString name;   // +0x18
	int field_0x2c;
};

#pragma code_seg(".text$0076CA20")
void DestroyRange_0076CA20(sEntry_0076CA20 *first, sEntry_0076CA20 *last)
{
	for (; first != last; ++first)
		first->~sEntry_0076CA20();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4GraphsViewWinProc/GM1246_0076CA20_M.cpp
// replaces-volatile: element destructor with a cRZString member
