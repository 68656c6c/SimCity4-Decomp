#include <string>
#include "cRZString.h"


struct sRecord_00813CB0
{
	int field_0x00, field_0x04;
	cRZString first;    // +0x08
	cRZString second;   // +0x1c
	int field_0x30, field_0x34, field_0x38;

	sRecord_00813CB0 &Assign(const sRecord_00813CB0 &other);
};

#pragma code_seg(".text$00813CB0")
sRecord_00813CB0 &sRecord_00813CB0::Assign(const sRecord_00813CB0 &other)
{
	field_0x00 = other.field_0x00;
	field_0x04 = other.field_0x04;
	first = other.first;
	second = other.second;
	field_0x30 = other.field_0x30;
	field_0x34 = other.field_0x34;
	field_0x38 = other.field_0x38;
	return *this;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1310_00813CB0_MU.cpp
// replaces-volatile: cRZString assignment
