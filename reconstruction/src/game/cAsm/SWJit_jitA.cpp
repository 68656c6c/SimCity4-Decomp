// f49: software rasterizer JIT assembler, integer emitters (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ECF80")
void cAsm::Load32(int r, const sEnc *e)
{
	cur.Reset();
	EmitOp(0x8b, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = k;
	wr = 1 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED010")
void cAsm::LoadZx8(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xb6, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = k;
	wr = 1 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED150")
void cAsm::Store16(const sEnc *e, int r)
{
	cur.Reset();
	Put(0x66);
	EmitOp(0x89, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 2;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = (1 << r) | k;
	wr = 0;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED1F0")
void cAsm::Store32(const sEnc *e, int r)
{
	cur.Reset();
	EmitOp(0x89, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 2;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = (1 << r) | k;
	wr = 0;
	q.push_back(cur);
}
#pragma code_seg()
