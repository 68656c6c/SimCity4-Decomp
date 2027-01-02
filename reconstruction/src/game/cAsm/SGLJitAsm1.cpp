// x86 assembler used by the software rasterizer's code generator (names inferred).
// Instruction records are 40 bytes: encoded bytes plus register masks for a scheduler.
#include <deque>
#include "cAsm.h"

// sEnc: an encoded operand: register mask, byte count, mod/rm byte, trailing bytes

#pragma code_seg(".text$008EC150")
sEnc *cAsm::MakeEnc(u32 reg, u32 scale, u32 disp)
{
	sEnc *e = (sEnc *)this;
	e->mask = 1 << reg;
	e->modrm = 4;
	e->n = 5;
	e->bytes[0] = (u8)((((u8)scale << 3) + (u8)reg) << 3) + 5;
	*(u32 *)&e->bytes[1] = disp;
	return e;
}

#pragma code_seg()
