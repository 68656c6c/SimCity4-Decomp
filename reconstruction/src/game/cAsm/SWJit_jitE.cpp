// f49: software rasterizer JIT assembler, MMX movd emitters (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EE270")
void cAsm::MovdFromMm(int r, int mm)
{
	cur.Reset();
	Put(0xf);
	Put(0x7e);
	Put(((mm - 8) << 3) + r);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 0x100 << mm;
	wr = 1 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE320")
void cAsm::MovdToMm(int mm, int r)
{
	cur.Reset();
	Put(0xf);
	Put(0x6e);
	Put(((mm - 8) << 3) + r);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 1 << r;
	wr = 0x100 << mm;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE3D0")
void cAsm::MovdToMmMem(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0x6e, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = k;
	wr = 0x100 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE510")
void cAsm::Mmx0F6F_RR(int mm, int r)
{
	cur.Reset();
	Put(0xf);
	Put(0x6f);
	Put(((mm - 8) << 3) + r);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 0x100 << r;
	wr = 0x100 << mm;
	q.push_back(cur);
}
#pragma code_seg(".text$008EFCC0")
void cAsm::Mmx0F76_RR(int mm, int r)
{
	cur.Reset();
	Put(0xf);
	Put(0x76);
	Put(((mm - 8) << 3) + r);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = 0x100 << r;
	wr = 0x100 << mm;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE5C0")
void cAsm::Mmx0F6F_RM(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0x6f, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = k;
	wr = 0x100 << r;
	q.push_back(cur);
}
#pragma code_seg()
