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
	virtual void vfn_0x14(const char *text, int *value);   // +0x14
};

struct sOwner_0059EB50
{
	char pad_0x00[0x90];
	cISink_0059EB50 *sink;   // +0x90
	char pad_0x94[0x3a0];
	std::string text;   // +0x434
	int field_0x440;
	int field_0x444;
};

#pragma code_seg(".text$0059EB50")
void __stdcall ResetText_0059EB50(sOwner_0059EB50 *owner)
{
	cISink_0059EB50 *sink = owner->sink;
	if (sink)
		sink->vfn_0x14(owner->text.c_str(), &owner->field_0x444);
	owner->text = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
