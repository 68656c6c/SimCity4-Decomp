// f49: software rasterizer JIT assembler, MMX register,memory emitters (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EE7B0")
void cAsm::Mmx0FDB_Mem_8EE7B0(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xdb, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg(".text$008EEB30")
void cAsm::Mmx0FED_Mem_8EEB30(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xed, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg(".text$008EEC80")
void cAsm::Mmx0FFE_Mem_8EEC80(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xfe, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg(".text$008EEDD0")
void cAsm::Mmx0FE9_Mem_8EEDD0(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xe9, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg(".text$008EEE70")
void cAsm::Mmx0FD9_Mem_8EEE70(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xd9, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF5F0")
void cAsm::Mmx0FE5_Mem_8EF5F0(int r, const sEnc *e)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0xe5, (u8)(r << 3), e);
	u32 k = e->mask;
	u32 m = 0x100 << r;
	cur.x3 = 2;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	rd = m | k;
	wr = m;
	q.push_back(cur);
}
#pragma code_seg()
