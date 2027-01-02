#include "cSC4EffectsManager.h"
#include "cRZCmdLine.h"

double __cdecl G167Atof_0090FC5B(const char *text);

// The count of the arguments is read through the vtable, slot 3; cRZCmdLine.h has no name for the slot.
struct cArguments_0058F160 : cIGZUnknown { virtual int argc() const; };

#pragma code_seg(".text$0058F160")
// The cheat "snow": heights of the snowline in winter and in summer, and its width.
bool cSC4EffectsManager::DoSnowCheat(cRZCmdLine &arguments)
{
	cArguments_0058F160 &list = reinterpret_cast<cArguments_0058F160 &>(arguments);
	if (list.argc() > 1)
		winterSnowline = (float)G167Atof_0090FC5B(arguments[1].ToChar());
	if (list.argc() > 2)
		summerSnowline = (float)G167Atof_0090FC5B(arguments[2].ToChar());
	if (list.argc() > 3)
		snowlineWidth = (float)G167Atof_0090FC5B(arguments[3].ToChar());
	SetSnowlineState(list.argc() > 1 || snowlineID == -1);
	return true;
}
#pragma code_seg()
