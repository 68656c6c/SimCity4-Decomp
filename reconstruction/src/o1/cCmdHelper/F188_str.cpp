// flags: o1
// cCmdF101 helper (class in f101_cmd.cpp; this = the primary object, unused):
// assigns the global default string [0x00B16E88] to a string. Called by S4/B3.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

extern const char *gDefName;   // 0x00B16E88

struct cCmdHelper
{
	void SetDefaultName(cRZString *dst, void *unused);
};

#pragma code_seg(".text$00942D50")
void cCmdHelper::SetDefaultName(cRZString *dst, void *)
{
	*dst = cRZString(gDefName);
}
#pragma code_seg()
