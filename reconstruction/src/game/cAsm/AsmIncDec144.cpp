// f49: software rasterizer JIT assembler, integer emitters D, near misses (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EDCB0")
void cAsm::IncR(int a)
{
	cur.Reset();
	Put(a + 0x40);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 1 << a;
	cur.x2 = (1 << a) | 0x10000;
	q.push_back(cur);
}
#pragma code_seg(".text$008EDD30")
void cAsm::DecR(int a)
{
	cur.Reset();
	Put(a + 0x48);
	cur.x3 = 1;
	cur.x0 = 0;
	cur.x1 = 1 << a;
	cur.x2 = (1 << a) | 0x10000;
	q.push_back(cur);
}
#pragma code_seg()
