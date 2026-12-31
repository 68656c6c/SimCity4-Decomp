// nSGLDX7 texture manager (/O2): drops the slot-map space of every texture level that is
// no longer referenced (see dec/f54_tex_nm.cpp for the table model). Names inferred.
#include <vector>
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;

void *operator new(size_t n);
void operator delete(void *p);

struct cTexTable
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32 freeCount;                    // +0x18
	u32 f1c, f20, f24;

	void ReleaseUnused();             // 0x008DE930
};

#pragma code_seg(".text$008DE930")
void cTexTable::ReleaseUnused()
{
	i32 n = entries.size();
	entries[0].fC0 = 0;
	for (i32 i = 1; i < n; i++)
	{
		sTexEntry *e = &entries[i];
		for (i32 l = 0; l < 9; l++)
		{
			sTexLevel *lv = &e->lvl[l];
			if (lv->d && lv->a && !(e->fC0 & (1 << l)))
			{
				sSlotMap *m = &maps[lv->b];
				m->FreeRange(lv->c, ((e->width - 1) >> l) + 1);
				lv->a = 0;
				if (m->freeCount == m->total)
				{
					i32 j = lv->b;
					operator delete(maps[j].buffer);
					maps[j].buffer = 0;
					maps[j].freeCount = 0;
				}
				lv->f11 = 1;
				f20++;
			}
		}
		entries[i].fC0 = 0;
	}
}
#pragma code_seg()
