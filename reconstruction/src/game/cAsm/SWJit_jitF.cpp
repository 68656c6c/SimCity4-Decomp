// f49: software rasterizer JIT assembler, integer emitters F (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ED0B0")
void cAsm::LoadZx16(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xb7, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = k;
	wr = 1 << r;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE470")
void cAsm::Mmx0F7E_Store(const sEnc *e, int r)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0x7e, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 2;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = (0x100 << r) | k;
	wr = 0;
	q.push_back(cur);
}
#pragma code_seg(".text$008EE660")
void cAsm::Mmx0F7F_Store(const sEnc *e, int r)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0x7f, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 2;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = (0x100 << r) | k;
	wr = 0;
	q.push_back(cur);
}
#pragma code_seg(".text$008ED5E0")
void cAsm::OpRM_3_8ED5E0(int r, const sEnc *e)
{
	cur.Reset();
	EmitOp(0x3, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	u32 m = 1 << r;
	rd = m | k;
	wr = m | 0x10000;
	q.push_back(cur);
}
#pragma code_seg(".text$008EDA40")
void cAsm::OpRM_2b_8EDA40(int r, const sEnc *e)
{
	cur.Reset();
	EmitOp(0x2b, (u8)(r << 3), e);
	u32 k = e->mask;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	u32 m = 1 << r;
	rd = m | k;
	wr = m | 0x10000;
	q.push_back(cur);
}
#pragma code_seg()
