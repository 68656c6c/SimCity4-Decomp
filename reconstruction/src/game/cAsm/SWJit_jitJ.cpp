// f49: software rasterizer JIT assembler, control-flow emitters (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EE200")
void cAsm::Ret()
{
	cur.Reset();
	Put(0xc3);
	cur.x3 = 4;
	cur.x0 = 3;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 0;
	wr = 0;
	Flush();
	WriteOut();
}
#pragma code_seg(".text$008EFF70")
void cAsm::Sfence()
{
	cur.Reset();
	Put(0xf);
	Put(0xae);
	Put(0xf8);
	cur.x3 = 1;
	cur.x0 = 3;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 0;
	wr = 0;
	Flush();
	WriteOut();
}
#pragma code_seg()
