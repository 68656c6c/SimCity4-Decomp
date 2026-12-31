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
	virtual void vfn_0x34(const char *text, int *value);   // +0x34
};

struct sOwner_0059E260
{
	char pad_0x00[0x90];
	cISink_0059E260 *sink;   // +0x90
	char pad_0x94[0x334];
	std::string text;   // +0x3c8
	int field_0x3d4;
	int field_0x3d8;
};

#pragma code_seg(".text$0059E260")
void __stdcall ResetText_0059E260(sOwner_0059E260 *owner)
{
	cISink_0059E260 *sink = owner->sink;
	if (sink)
		sink->vfn_0x34(owner->text.c_str(), &owner->field_0x3d8);
	owner->text = cRZString("");
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
