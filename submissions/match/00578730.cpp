#include <string>
#include "cRZString.h"


struct sNamedEntry_00578730
{
	cRZString name;
	int values[3];
};

#pragma code_seg(".text$00578730")
void DestroyRange_00578730(sNamedEntry_00578730 *first, sNamedEntry_00578730 *last)
{
	for (; first != last; ++first)
		first->~sNamedEntry_00578730();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1246_00578730_M.cpp
// replaces-volatile: element destructor with a cRZString member
