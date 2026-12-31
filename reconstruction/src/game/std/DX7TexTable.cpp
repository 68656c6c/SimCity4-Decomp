// nSGLDX7 texture manager (Mac: nSGLDX7::cTextureManager): texture record table, slot maps and
// the vector<sTexEntry>/vector<sSlotMap> template instances (/O2). Names inferred.
#include <vector>
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;

void *operator new(size_t n);
void operator delete(void *p);

template<class T> inline const T &maxref(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32 freeCount;                    // +0x18
	u32 f1c, f20, f24;

	cTexTable();
	~cTexTable();
	void Resize(u32 n);                         // 0x008DF260
	void Resize2(u32 n, const sTexEntry &v);    // 0x008DF1F0
	void FreeEntry(u32 tex);                    // 0x008DEA60
	bool Fn8DEB20(u32 tex, i32 w, i32 h);       // 0x008DEB20
	void Fn8DF330(i32 n, u32 *out);             // 0x008DF330
};

#pragma code_seg(".text$008DF1F0")
void cTexTable::Resize2(u32 n, const sTexEntry &v)
{
	if (n < entries.size())
		entries.erase(entries.begin() + n, entries.end());
	else
		entries.insert(entries.end(), n - entries.size(), v);
}

#pragma code_seg(".text$008DF2E0")
cTexTable::cTexTable()
{
	freeCount = 0; f1c = 0; f20 = 0; f24 = 0;
	Resize(1);
	entries[0].valid = 1;
	entries[0].height = 0;
	entries[0].width = 0;
}
#pragma code_seg()
template <int N> struct cAnchor
{
	void Run(std::vector<sTexEntry> &v, std::vector<sSlotMap> &w, const sTexEntry &e, const sSlotMap &r, u32 n)
	{
		v.push_back(e);
		v.insert(v.begin(), n, e);
		w.push_back(r);
		w.insert(w.begin(), n, r);
	}
};
template struct cAnchor<0>;
// @place 008DEC30 ?_M_insert_overflow@?$vector@UsTexEntry@@V?$allocator@UsTexEntry@@@_STL@@@_STL@@IAEXPAUsTexEntry@@ABU3@ABU__false_type@2@I_N@Z
// @place 008DED50 ?_M_insert_overflow@?$vector@UsSlotMap@@V?$allocator@UsSlotMap@@@_STL@@@_STL@@IAEXPAUsSlotMap@@ABU3@ABU__false_type@2@I_N@Z
// @place 008DEF60 ?_M_fill_insert@?$vector@UsTexEntry@@V?$allocator@UsTexEntry@@@_STL@@@_STL@@QAEXPAUsTexEntry@@IABU3@@Z
// @place 008DF0B0 ?_M_fill_insert@?$vector@UsSlotMap@@V?$allocator@UsSlotMap@@@_STL@@@_STL@@QAEXPAUsSlotMap@@IABU3@@Z
