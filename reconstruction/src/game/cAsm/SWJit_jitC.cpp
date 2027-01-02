// f49: software rasterizer JIT assembler, integer emitters C (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ED860")
void cAsm::Cmp16RM(int r, const sEnc *e)
{
	cur.Reset();
	Put(0x66);
	EmitOp(0x3b, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = (1 << r) | k;
	wr = 0x10000;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED900")
void cAsm::Cmp32RM(int r, const sEnc *e)
{
	cur.Reset();
	EmitOp(0x3b, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = (1 << r) | k;
	wr = 0x10000;
	q.push_back(cur);
}
#pragma code_seg()
