// flags: o1
#include "cGZWinGrid.h"
#include "cIGZBuffer.h"

#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$009A60BB")
void cGZWinGrid::DrawCellBackground(OwnerDrawInfo &p)
{
	cRZRect r = *p.rect;
	uint32_t fl = flags;
	if ((fl & 0x20) && gridColorA != 0x40000000)
		r.left += gridLineWidthA;
	if ((fl & 0x40) && gridColorB != 0x40000000)
		r.top += gridLineWidthB;
	cRZRect r2 = r;
	if (p.clip)
		r2.Intersect(r2, *p.clip);
	if (p.selected)
	{
		if (p.format->colors[5] != 0x40000000 && !(fl & 0x80000) && p.buffer->Lock(0x8001))
		{
			p.buffer->Fill(p.format->colors[5], r2, 0);
			p.buffer->Unlock(0x8001);
		}
	}
	else if (p.format->colors[1] != 0x40000000 && p.buffer->Lock(0x8001))
	{
		p.buffer->Fill(p.format->colors[1], r2, 0);
		p.buffer->Unlock(0x8001);
	}
}
#pragma code_seg()
