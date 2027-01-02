// f49: software rasterizer JIT assembler, flush (names inferred)
#include <deque>
#include <string.h>
#include "cAsm.h"

#pragma code_seg(".text$008ECCA0")
void cAsm::Flush()
{
	int state = 0;
	while (!q.empty())
	{
		std::deque<sInst>::iterator it = q.begin();
		sInst &i = *it;
		u8 *p = out;
		for (int k = 0; k < (int)i.len; k++)
			*p++ = i.code[k].v;
		out = p;
		if ((int)i.x3 > 1)
			state = 1;
		else
		{
			state++;
			if (state > 2)
				state = 0;
		}
		q.erase(it);
	}
}
#pragma code_seg()
