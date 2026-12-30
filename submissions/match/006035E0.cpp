#include <string>
#include "cRZString.h"


class cSLString_006035E0 : public cRZString
{
public:
	cSLString_006035E0 &operator=(const cSLString_006035E0 &other);

private:
	int field_0x14, field_0x18, field_0x1c;
};

#pragma code_seg(".text$006035E0")
cSLString_006035E0 &cSLString_006035E0::operator=(const cSLString_006035E0 &other)
{
	if (&other != this)
	{
		cRZString::operator=(other);
		field_0x14 = other.field_0x14;
		field_0x18 = other.field_0x18;
		field_0x1c = other.field_0x1c;
	}
	return *this;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSLString/PRM_006035E0_M.cpp
// replaces-volatile: cRZString base assignment
