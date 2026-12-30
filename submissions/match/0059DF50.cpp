#include <string>
#include "cRZString.h"

class cISink_0059DF50
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void Release(int first, int *last);   // +0x2c
};

// The text field is used as a plain std::string; its words are also handed to the sink.
struct sOwner_0059DF50
{
	char pad_0x00[0x90];
	cISink_0059DF50 *sink;   // +0x90
	char pad_0x94[0x2bc];
	union
	{
		int words[4];   // +0x350
		char text[0x10];
	};
	int field_0x360;

	std::string &Text() { return *reinterpret_cast<std::string *>(text); }
};

#pragma code_seg(".text$0059DF50")
void __stdcall ResetText_0059DF50(sOwner_0059DF50 *owner)
{
	cISink_0059DF50 *sink = owner->sink;
	if (sink)
		sink->Release(owner->words[0], &owner->field_0x360);
	owner->Text() = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0059DF50_M.cpp
// replaces-volatile: temporary cRZString assigned to a std::string
