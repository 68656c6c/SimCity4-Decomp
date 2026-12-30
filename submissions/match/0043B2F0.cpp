#include <string>
#include "cRZString.h"


struct sNamePair_0043B2F0
{
	int id;
	cRZString first;    // +0x04
	cRZString second;   // +0x18
	bool field_0x2c, field_0x2d;

	sNamePair_0043B2F0 &Assign(const sNamePair_0043B2F0 &other);
};

#pragma code_seg(".text$0043B2F0")
sNamePair_0043B2F0 &sNamePair_0043B2F0::Assign(const sNamePair_0043B2F0 &other)
{
	id = other.id;
	first = other.first;
	second = other.second;
	field_0x2c = other.field_0x2c;
	field_0x2d = other.field_0x2d;
	return *this;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4MySimPool/GM1305_0043B2F0_M.cpp
// replaces-volatile: cRZString assignment
