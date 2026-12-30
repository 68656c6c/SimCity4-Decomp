#include <string>
#include "cRZString.h"

class cISink_0059EB50
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Release(int first, int *last);   // +0x14
};

// The text field is used as a plain std::string; its words are also handed to the sink.
struct sOwner_0059EB50
{
	char pad_0x00[0x90];
	cISink_0059EB50 *sink;   // +0x90
	char pad_0x94[0x3a0];
	union
	{
		int words[4];   // +0x434
		char text[0x10];
	};
	int field_0x444;

	std::string &Text() { return *reinterpret_cast<std::string *>(text); }
};

#pragma code_seg(".text$0059EB50")
void __stdcall ResetText_0059EB50(sOwner_0059EB50 *owner)
{
	cISink_0059EB50 *sink = owner->sink;
	if (sink)
		sink->Release(owner->words[0], &owner->field_0x444);
	owner->Text() = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/anonymous_namespace/GM1257_0059EB50_M.cpp
// replaces-volatile: temporary cRZString assigned to a std::string
