#include <string>
#include "cRZString.h"

class cISink_0059DCF0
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
	virtual void vfn_0x24(const char *text, int *value);   // +0x24
};

struct sOwner_0059DCF0
{
	char pad_0x00[0x90];
	cISink_0059DCF0 *sink;   // +0x90
	char pad_0x94[0x268];
	std::string text;   // +0x2fc
	int field_0x308;
	int field_0x30c;
};

#pragma code_seg(".text$0059DCF0")
void __stdcall ResetText_0059DCF0(sOwner_0059DCF0 *owner)
{
	cISink_0059DCF0 *sink = owner->sink;
	if (sink)
		sink->vfn_0x24(owner->text.c_str(), &owner->field_0x30c);
	owner->text = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
