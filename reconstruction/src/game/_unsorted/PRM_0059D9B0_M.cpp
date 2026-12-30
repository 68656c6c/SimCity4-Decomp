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
	virtual void vfn_0x1c(const char *text, int *value);   // +0x1c
};

struct sOwner_0059D9B0
{
	char pad_0x00[0x90];
	cISink_0059D9B0 *sink;   // +0x90
	char pad_0x94[0x4c];
	std::string text;   // +0xe0
	int field_0xec;
	int field_0xf0;
};

#pragma code_seg(".text$0059D9B0")
void __stdcall ResetText_0059D9B0(sOwner_0059D9B0 *owner)
{
	cISink_0059D9B0 *sink = owner->sink;
	if (sink)
		sink->vfn_0x1c(owner->text.c_str(), &owner->field_0xf0);
	owner->text = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
