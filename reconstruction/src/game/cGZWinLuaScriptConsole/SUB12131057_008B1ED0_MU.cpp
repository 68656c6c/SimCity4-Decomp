#include <string.h>
#include <string>
#include "cRZString.h"

void RZGetServiceE0203660String07_008B1ED0(cRZString &out);  // 0x00913DDE

#pragma code_seg(".text$008B1ED0")
bool __stdcall BuildTestScriptsPath_008B1ED0(cRZString &out)
{
	RZGetServiceE0203660String07_008B1ED0(out);
	const char *p = "Scripts";
	out.append(p, p + 7);
	out.push_back(0x5c);
	const char *q = "TestScripts";
	out.append(q, q + 11);
	out.push_back(0x5c);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
