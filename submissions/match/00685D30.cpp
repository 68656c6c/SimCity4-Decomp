#include <string>
#include "cRZString.h"


class cIReference_00685D30
{
public:
	virtual bool QueryInterface(unsigned int id, void **out) = 0;
	virtual unsigned int AddRef() = 0;
	virtual unsigned int Release() = 0;
};

struct sReference_00685D30
{
	cIReference_00685D30 *object;

	~sReference_00685D30() { if (object) object->Release(); }
};

struct sEntry_00685D30
{
	int field_0x00, field_0x04;
	cRZString name;                // +0x08
	sReference_00685D30 reference;        // +0x1c
};

#pragma code_seg(".text$00685D30")
void DestroyRange_00685D30(sEntry_00685D30 *first, sEntry_00685D30 *last)
{
	for (; first != last; ++first)
		first->~sEntry_00685D30();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSCResourceCatalogView/GM1249_00685D30_M.cpp
// replaces-volatile: element destructor with a cRZString member and a reference
