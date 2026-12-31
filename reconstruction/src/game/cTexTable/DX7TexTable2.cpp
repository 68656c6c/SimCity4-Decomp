// nSGLDX7 texture manager table, part 2 (cTexTable members; names inferred, see f54_tex.cpp):
// resize, per-level dirty marking and refresh.
#include <vector>
#include <string.h>
#pragma intrinsic(memcpy)
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

void *operator new(unsigned int n);

template<class T> inline const T &maxref(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32 freeCount;                    // +0x18
	u32 f1c, f20, f24;

	void Resize2(u32 n, const sTexEntry &v);    // 0x008DF1F0
	void Resize(u32 n);                         // 0x008DF260
	bool Upload(u32 tex, i32 level, i32 x, i32 y, i32 w, i32 h, i32 fmt, i32 flag, const void *data, i32 pitch);   // 0x008DF550
	u32 AllocMap(i32 h);                        // 0x008DF410
	void Refresh(u32 tex, i32 level);           // 0x008DF7A0
	u32 MarkDirty(u32 tex, i32 level);          // 0x008DF820
};

#pragma code_seg(".text$008DF260")
void cTexTable::Resize(u32 n)
{
	sTexEntry t;
	Resize2(n, t);
}

#pragma code_seg(".text$008DF7A0")
void cTexTable::Refresh(u32 tex, i32 level)
{
	sTexEntry *e = &entries[tex];
	sTexLevel *l = &e->lvl[level];
	void *d = (void *)l->d;
	if (d)
	{
		i32 w = ((e->width - 1) >> level) + 1;
		Upload(tex, level, 0, 0, w, ((e->height - 1) >> level) + 1, (l->f10 != 0) + 8, 1, d, w);
		l->f11 = 0;
		f24++;
	}
}

#pragma code_seg(".text$008DF820")
u32 cTexTable::MarkDirty(u32 tex, i32 level)
{
	sTexLevel *l = &entries[tex].lvl[level];
	entries[tex].fC0 |= 1 << level;
	if (l->d && l->f11)
		Refresh(tex, level);
	return l->a;
}
#pragma code_seg()
