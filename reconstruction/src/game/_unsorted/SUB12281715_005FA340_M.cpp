// codegen-only: novtable on both string interfaces; the plain form keeps one dead vtable store (0.010)
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <stdio.h>
#include "gzcom.h"
#include "sc4_asm.h"
#include "cRZString.h"

// 0x0090FFB1
void *RZMemset(void *dst, int value, uint32_t count);

// Raises the named processor exception on purpose, to test the crash handler.
// (named after the script command CreateException, 0x0BC24F90, that calls it; the other function names are inferred)
#pragma code_seg(".text$005FA340")
void CreateException(const cRZString &exceptionName)
{
	cRZString name(exceptionName);
	name.MakeLower();
	char buffer[1024];
	if (name == "access violation" || name == "av")
	{
		*(char *)0xFE000000 = 0;
		sprintf(buffer, "", 0xFE000000);
	}
	else if (name == "illegal instruction" || name == "ii")
	{
		RaiseIllegalInstruction();
	}
	else if (name == "division by zero" || name == "dz")
	{
		int size = exceptionName.size();
		sprintf(buffer, "", 1, size, 7 / (1 / size));
	}
	else if (name == "stack overflow" || name == "so")
	{
		sprintf(buffer, "");
		CreateException(exceptionName);
	}
	else if (name == "stack trash" || name == "st")
	{
		RZMemset(0, 0, 0x800);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
