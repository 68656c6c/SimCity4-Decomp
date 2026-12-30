#include <string>
#include "cRZString.h"

class cISink_0059D9B0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void Release(int first, int *last);   // +0x1c
};

// The text field is used as a plain std::string; its words are also handed to the sink.
struct sOwner_0059D9B0
{
	char pad_0x00[0x90];
	cISink_0059D9B0 *sink;   // +0x90
	char pad_0x94[0x4c];
	union
	{
		int words[4];   // +0xe0
		char text[0x10];
	};
	int field_0xf0;

	std::string &Text() { return *reinterpret_cast<std::string *>(text); }
};

#pragma code_seg(".text$0059D9B0")
void __stdcall ResetText_0059D9B0(sOwner_0059D9B0 *owner)
{
	cISink_0059D9B0 *sink = owner->sink;
	if (sink)
		sink->Release(owner->words[0], &owner->field_0xf0);
	owner->Text() = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0059D9B0_M.cpp
// replaces-volatile: temporary cRZString assigned to a std::string
