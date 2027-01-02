// flags: o1
// The tree window (interface 0x3AE8BAD2, vtables 0x00AE3240 and 0x00AE2FE0); class and members in cGZWinF2.h.
#include <map>
#include <string>
#include "gzcom.h"
#include "cGZWinF2.h"

#pragma code_seg(".text$009CFA1D")
void cGZWinF2::SelfDestroy()
{
	Shutdown();
	delete this;
}

#pragma code_seg()
