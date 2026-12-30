// flags: o1
// std::sort<cRZString*, cFileTimeCompare> and vector<cGZPlayListEntry> template instances of the
// playlist shuffler (0x8D50B2-0x8D5E50). Needs noinline definitions of the cRZString members the
// original calls out of line (cl uses their bodies for dead-store elimination).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

int RZGetFileTime(const cRZString &path, int kind);   // 0x00918CB1 (cdecl)
int RZGetFileTime(const cRZString &path, int kind);
class cFileTimeCompare
{
public:
	__declspec(noinline) cFileTimeCompare(const cRZString &d) : dir(d) {}   // 0x008D3BE2
	__declspec(noinline) bool operator()(const cRZString &a, const cRZString &b) const   // 0x008D3C67
	{
		cRZString sa(dir + a);
		cRZString sb(dir + b);
		return RZGetFileTime(sa, 2) > RZGetFileTime(sb, 2);
	}
	cRZString dir;
};
class cGZPlayListEntry
{
public:
	cGZPlayListEntry(const cGZPlayListEntry &o);                          // 0x008D3C38
	cGZPlayListEntry(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry &operator=(const cGZPlayListEntry &o);               // 0x008D50DB
	~cGZPlayListEntry();                                                  // 0x0091C947
	cRZString title;
	cRZString path;
	uint32_t length;
};

template <int N> struct cAnchor
{
	void Run(cRZString &dir, std::list<cRZString> &items, int strategy)
	{
		if (items.begin() != items.end())
		{
			std::vector<cRZString> v;
			for (std::list<cRZString>::iterator it = items.begin(); it != items.end(); ++it)
				v.push_back(*it);
			if (strategy == 1)
				std::sort(v.begin(), v.end(), cFileTimeCompare(dir));
			else
				std::random_shuffle(v.begin(), v.end());
			items.clear();
			for (int i = 0; i < (int)v.size(); ++i)
				items.push_back(v[i]);
		}
	}
	void Run2(std::vector<cGZPlayListEntry> &e, const cGZPlayListEntry &x)
	{
		e.push_back(x);
		e.reserve(5);
	}
};
template struct cAnchor<0>;
// @place 008D50B2 ??$__uninitialized_copy@PAVcGZPlayListEntry@@PAV1@@_STL@@YAPAVcGZPlayListEntry@@PAV1@00ABU__false_type@0@@Z
// @place 008D6230 ??$__uninitialized_fill_n@PAVcGZPlayListEntry@@IV1@@_STL@@YAPAVcGZPlayListEntry@@PAV1@IABV1@ABU__false_type@0@@Z
// @place 008D64AB ?push_back@?$vector@VcGZPlayListEntry@@V?$allocator@VcGZPlayListEntry@@@_STL@@@_STL@@QAEXABVcGZPlayListEntry@@@Z
// @place 008D5102 ??$__unguarded_linear_insert@PAVcRZString@@V1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@V1@VcFileTimeCompare@@@Z
// @place 008D5158 ??$__push_heap@PAVcRZString@@HV1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@HHV1@VcFileTimeCompare@@@Z
// @place 008D52DF ??$__unguarded_insertion_sort_aux@PAVcRZString@@V1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@00VcFileTimeCompare@@@Z
// @place 008D5355 ??$__adjust_heap@PAVcRZString@@HV1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@HHV1@VcFileTimeCompare@@@Z
// @place 008D5515 ??$__pop_heap@PAVcRZString@@V1@VcFileTimeCompare@@H@_STL@@YAXPAVcRZString@@00V1@VcFileTimeCompare@@PAH@Z
// @place 008D5580 ??$__make_heap@PAVcRZString@@VcFileTimeCompare@@V1@H@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@0PAH@Z
// @place 008D562B ??$__pop_heap_aux@PAVcRZString@@V1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@00VcFileTimeCompare@@@Z
// @place 008D57B9 ??$make_heap@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D5A7D ??$__linear_insert@PAVcRZString@@V1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0V1@VcFileTimeCompare@@@Z
// @place 008D5B03 ??$sort_heap@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D5B62 ??$__insertion_sort@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D5BBA ??$__partial_sort@PAVcRZString@@V1@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@000VcFileTimeCompare@@@Z
// @place 008D5C8F ??$__final_insertion_sort@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D5D06 ??$partial_sort@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@00VcFileTimeCompare@@@Z
// @place 008D5D3F ??$__introsort_loop@PAVcRZString@@V1@HVcFileTimeCompare@@@_STL@@YAXPAVcRZString@@00HVcFileTimeCompare@@@Z
// @place 008D5E50 ??$sort@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D54DF ??$__unguarded_insertion_sort@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
// @place 008D57F1 ??$pop_heap@PAVcRZString@@VcFileTimeCompare@@@_STL@@YAXPAVcRZString@@0VcFileTimeCompare@@@Z
