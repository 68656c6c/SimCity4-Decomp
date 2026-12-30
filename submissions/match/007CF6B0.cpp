#include <string>
#include "cRZString.h"


struct sKeyedName_007CF6B0
{
	int key;
	cRZString name;
};

#pragma code_seg(".text$007CF6B0")
void DestroyRange_007CF6B0(sKeyedName_007CF6B0 *first, sKeyedName_007CF6B0 *last)
{
	for (; first != last; ++first)
		first->~sKeyedName_007CF6B0();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ConfigRuleManager/GM1246_007CF6B0_M.cpp
// replaces-volatile: element destructor with a cRZString member
