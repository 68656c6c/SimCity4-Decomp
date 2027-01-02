// f49: software rasterizer JIT assembler, MMX shift-by-immediate emitters (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EEFC0")
void cAsm::MmxShift0F71_8EEFC0(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x71);
	Put(a - 0x10);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF070")
void cAsm::MmxShift0F72_8EF070(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x72);
	Put(a - 0x10);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF120")
void cAsm::MmxShift0F71_8EF120(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x71);
	Put(a - 0x30);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF1D0")
void cAsm::MmxShift0F72_8EF1D0(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x72);
	Put(a - 0x30);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF280")
void cAsm::MmxShift0F73_8EF280(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x73);
	Put(a - 0x30);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF330")
void cAsm::MmxShift0F71_8EF330(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x71);
	Put(a - 0x20);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg(".text$008EF3E0")
void cAsm::MmxShift0F72_8EF3E0(int a, u8 imm)
{
	cur.Reset();
	Put(0xf);
	Put(0x72);
	Put(a - 0x20);
	Put(imm);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 0x100 << a;
	cur.x2 = 0x100 << a;
	q.push_back(cur);
}
#pragma code_seg()
