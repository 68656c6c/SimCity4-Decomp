// nSGLDX7 texture manager (Mac: nSGLDX7::cTextureManager): texture record table, slot maps and
// the vector<sTexEntry>/vector<sSlotMap> template instances (/O2). Names inferred.
#include <vector>
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8_008DEE80;
typedef unsigned short u16_008DEE80;
typedef unsigned int u32_008DEE80;
typedef int i32_008DEE80;

void *operator new(size_t n);
void operator delete(void *p);

template<class T> inline const T &maxref_008DEE80(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable_008DEE80
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32_008DEE80 freeCount;                    // +0x18
	u32_008DEE80 f1c, f20, f24;

	cTexTable_008DEE80();
	~cTexTable_008DEE80();
	void Resize(u32_008DEE80 n);                         // 0x008DF260
	void Resize2_008DEE80(u32_008DEE80 n, const sTexEntry &v);    // 0x008DF1F0
	void FreeEntry_008DEE80(u32_008DEE80 tex);                    // 0x008DEA60
	bool Fn8DEB20_008DEE80(u32_008DEE80 tex, i32_008DEE80 w, i32_008DEE80 h);       // 0x008DEB20
	void Fn8DF330_008DEE80(i32_008DEE80 n, u32_008DEE80 *out);             // 0x008DF330
};

#pragma code_seg(".text$008DEE80")
cTexTable_008DEE80::~cTexTable_008DEE80()
{
	i32_008DEE80 n = maps.size();
	for (i32_008DEE80 i = 0; i < n; i++)
		operator delete(maps[i].buffer);
	n = entries.size();
	for (i32_008DEE80 i = 0; i < n; i++)
		for (i32_008DEE80 k = 0; k < 9; k++)
		{
			sTexLevel &l = entries[i].lvl[k];
			operator delete((void *)l.d);
			l.d = 0;
		}
}



#pragma code_seg()
template <int N> struct cAnchor_008DEE80
{
	void Run(std::vector<sTexEntry> &v, std::vector<sSlotMap> &w, const sTexEntry &e, const sSlotMap &r, u32_008DEE80 n)
	{
		v.push_back(e);
		v.insert(v.begin(), n, e);
		w.push_back(r);
		w.insert(w.begin(), n, r);
	}
};
template struct cAnchor_008DEE80<0>;
// submitted: e8-a; model claude-fable-5-2
