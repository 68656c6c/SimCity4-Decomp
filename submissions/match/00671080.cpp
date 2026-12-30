#include <string>
#include "cRZString.h"


class cPropertyValue_00671080
{
public:
	cPropertyValue_00671080 &operator=(const cPropertyValue_00671080 &other);
};

struct sPropertyInfo_00671080
{
	int field_0x00, field_0x04, field_0x08, field_0x0c;
	cRZString first;             // +0x10
	cRZString second;            // +0x24
	int field_0x38, field_0x3c;
	cRZString third;             // +0x40
	int field_0x54, field_0x58;
	cPropertyValue_00671080 value;      // +0x5c

	sPropertyInfo_00671080 &Assign(const sPropertyInfo_00671080 &other);
};

#pragma code_seg(".text$00671080")
sPropertyInfo_00671080 &sPropertyInfo_00671080::Assign(const sPropertyInfo_00671080 &other)
{
	field_0x00 = other.field_0x00;
	field_0x04 = other.field_0x04;
	field_0x08 = other.field_0x08;
	field_0x0c = other.field_0x0c;
	first = other.first;
	second = other.second;
	field_0x38 = other.field_0x38;
	field_0x3c = other.field_0x3c;
	third = other.third;
	field_0x54 = other.field_0x54;
	field_0x58 = other.field_0x58;
	value = other.value;
	return *this;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSCPropertyView/GM1336_00671080_MU.cpp
// replaces-volatile: cRZString assignment
