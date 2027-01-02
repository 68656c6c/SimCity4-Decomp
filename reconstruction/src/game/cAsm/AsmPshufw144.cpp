// f49: software rasterizer JIT assembler, MMX/SSE emitters H, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EFD70")
void cAsm::MmxPshufw(int a, int b, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x70);
	Put(((a - 8) << 3) + b);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = 0x100 << b;
	wr = 0x100 << a;
	{ sInst &t = cur; q.push_back(t); }
}
#pragma code_seg()
