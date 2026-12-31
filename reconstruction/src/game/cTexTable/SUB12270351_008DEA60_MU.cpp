// nSGLDX7 texture manager (Mac: nSGLDX7::cTextureManager): texture record table, slot maps and
// the vector<sTexEntry>/vector<sSlotMap> template instances (/O2). Names inferred.
#include <vector>
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8_008DEA60;
typedef unsigned short u16_008DEA60;
typedef unsigned int u32_008DEA60;
typedef int i32_008DEA60;

void *operator new(size_t n);
void operator delete(void *p);

template<class T> inline const T &maxref_008DEA60(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable_008DEA60
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32_008DEA60 freeCount;                    // +0x18
	u32_008DEA60 f1c, f20, f24;

	cTexTable_008DEA60();
	~cTexTable_008DEA60();
	void Resize(u32_008DEA60 n);                         // 0x008DF260
	void Resize2_008DEA60(u32_008DEA60 n, const sTexEntry &v);    // 0x008DF1F0
	void FreeEntry(u32_008DEA60 tex);                    // 0x008DEA60
	bool Fn8DEB20_008DEA60(u32_008DEA60 tex, i32_008DEA60 w, i32_008DEA60 h);       // 0x008DEB20
	void Fn8DF330_008DEA60(i32_008DEA60 n, u32_008DEA60 *out);             // 0x008DF330
};

#pragma code_seg(".text$008DEA60")
void cTexTable_008DEA60::FreeEntry(u32_008DEA60 tex)
{
	sTexEntry *e = &entries[tex];
	for (i32_008DEA60 i = 0; i < 9; i++)
	{
		sTexLevel *l = &e->lvl[i];
		if (l->a)
		{
			sSlotMap *m = &maps[l->b];
			m->FreeRange(l->c, ((e->width - 1) >> i) + 1);
			l->a = 0;
			if (m->freeCount == m->total)
			{
				i32_008DEA60 j = l->b; operator delete(maps[j].buffer); maps[j].buffer = 0; maps[j].freeCount = 0;
			}
		}
		operator delete((void *)l->d);
		l->d = 0;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
