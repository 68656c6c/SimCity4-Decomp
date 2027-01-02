// f49: software rasterizer JIT assembler, integer emitters D (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EDDB0")
void cAsm::Lea(int r, const sEnc *e)
{
	cur.Reset();
	EmitOp(0x8d, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = k;
	wr = 1 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008EDE40")
void cAsm::ImulRM(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xaf, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	u32 m = 1 << r;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg()
