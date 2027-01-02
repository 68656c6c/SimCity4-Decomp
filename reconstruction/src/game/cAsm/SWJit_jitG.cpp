// f49: software rasterizer JIT assembler, integer emitters G (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ECE20")
void cAsm::MovRR(int a, int b)
{
	cur.Reset();
	Put(0x8b);
	Put(((a - 8) << 3) + b);
	cur.x3 = 1;
	cur.x0 = 0;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = 1 << b;
	wr = 1 << a;
	q.push_back(cur);
}
#pragma code_seg()
