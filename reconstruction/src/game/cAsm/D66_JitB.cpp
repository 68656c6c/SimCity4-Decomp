// f49: software rasterizer JIT assembler, integer emitters B, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ED3C0")
void cAsm::Op81RI(int a, u32 imm)
{
	cur.Reset();
	Put(0x81);
	Put(a - 0x20);
	Put32(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	u32 m = 1 << a;
	rd = m;
	wr = m | 0x10000;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED670")
void cAsm::Op81RI_8ED670(int a, u32 imm)
{
	cur.Reset();
	Put(0x81);
	Put(a - 0x40);
	Put32(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	u32 m = 1 << a;
	rd = m;
	wr = m | 0x10000;
	q.push_back(cur);
}
#pragma code_seg()
