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
	virtual void vfn_0x2c(const char *text, int *value);   // +0x2c
};

struct sOwner_0059DF50
{
	char pad_0x00[0x90];
	cISink_0059DF50 *sink;   // +0x90
	char pad_0x94[0x2bc];
	std::string text;   // +0x350
	int field_0x35c;
	int field_0x360;
};

#pragma code_seg(".text$0059DF50")
void __stdcall ResetText_0059DF50(sOwner_0059DF50 *owner)
{
	cISink_0059DF50 *sink = owner->sink;
	if (sink)
		sink->vfn_0x2c(owner->text.c_str(), &owner->field_0x360);
	owner->text = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
