// f49: software rasterizer JIT assembler, control-flow emitters (targets) (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008EE160")
void cAsm::JccRel8To(int cc, u8 *target)
{
	Flush();
	cur.Reset();
	int rel = target - out - 2;
	if ((signed char)rel == rel)
	{
		Put(cc + 0x70);
		Put(rel);
		cur.x3 = 1;
		cur.x0 = 3;
		u32 &rd = cur.x1;
		u32 &wr = cur.x2;
		rd = 0;
		wr = 0;
		Flush();
		WriteOut();
	}
	else
		JccRel32To(cc, target);
}
#pragma code_seg()
