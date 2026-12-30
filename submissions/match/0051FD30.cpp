#include <string>
#include "cRZString.h"


struct sThreeNames_0051FD30
{
	cRZString first, second, third;   // +0x00, +0x14, +0x28
	int field_0x3c;

	sThreeNames_0051FD30 &Assign(const sThreeNames_0051FD30 &other);
};

#pragma code_seg(".text$0051FD30")
sThreeNames_0051FD30 &sThreeNames_0051FD30::Assign(const sThreeNames_0051FD30 &other)
{
	first = other.first;
	second = other.second;
	third = other.third;
	field_0x3c = other.field_0x3c;
	return *this;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0051FD30_M.cpp
// replaces-volatile: cRZString assignment
