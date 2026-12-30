#include <string>
#include "cRZString.h"

class cISink_0059E260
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
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void Release(int first, int *last);   // +0x34
};

// The text field is used as a plain std::string; its words are also handed to the sink.
struct sOwner_0059E260
{
	char pad_0x00[0x90];
	cISink_0059E260 *sink;   // +0x90
	char pad_0x94[0x334];
	union
	{
		int words[4];   // +0x3c8
		char text[0x10];
	};
	int field_0x3d8;

	std::string &Text() { return *reinterpret_cast<std::string *>(text); }
};

#pragma code_seg(".text$0059E260")
void __stdcall ResetText_0059E260(sOwner_0059E260 *owner)
{
	cISink_0059E260 *sink = owner->sink;
	if (sink)
		sink->Release(owner->words[0], &owner->field_0x3d8);
	owner->Text() = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/anonymous_namespace/GM1257_0059E260_M.cpp
// replaces-volatile: temporary cRZString assigned to a std::string
