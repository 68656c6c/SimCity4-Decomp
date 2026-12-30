#include <string>
#include "cRZString.h"


class cIObject_00621C90
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
};

class cOwner_00621C90
{
public:
	~cOwner_00621C90();

private:
	bool active;
	cIObject_00621C90 *object;   // +0x04
	bool field_0x08;
	cRZString first;      // +0x0c
	cRZString second;     // +0x20
};

#pragma code_seg(".text$00621C90")
cOwner_00621C90::~cOwner_00621C90()
{
	if (active)
	{
		active = false;
		if (object)
		{
			object->Release();
			object = 0;
			field_0x08 = false;
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1306_00621C90_M.cpp
// replaces-volatile: two cRZString members destroyed by the compiler
