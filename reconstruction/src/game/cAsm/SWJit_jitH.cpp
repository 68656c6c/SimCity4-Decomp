// f49: software rasterizer JIT assembler, MMX/SSE emitters H (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EFE30")
void cAsm::Prefetch(const sEnc *e, u8 hint)
{
	cur.Reset();
	Put(0xf);
	EmitOp(0x18, (u8)(hint << 3), e);
	u32 k = e->mask;
	cur.x3 = 1;
	cur.x0 = 1;
	u32 &rd = cur.x1;
	u32 &wr = cur.x2;
	
	rd = k;
	wr = 0;
	q.push_back(cur);
}
#pragma code_seg()
