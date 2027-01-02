// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio, cRZDiskRadioStation, cGZPlayList).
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

// comparator of the playlist sort: newest file first (holds the directory prefix)
class cFileTimeCompare
{
public:
	cFileTimeCompare(const cRZString &d);   // 0x008D3BE2
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x008D3C67
	cRZString dir;
};

class cDiskRadio
{
public:
	void ShufflePlayList(cRZString &dir, std::list<cRZString> &items, int strategy);   // 0x008D5EC3
};

// the object at +0x40 of a disk station is its song
#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D3C67")
bool cFileTimeCompare::operator()(const cRZString &a, const cRZString &b) const
{
	cRZString sa(dir + a);
	cRZString sb(dir + b);
	return RZGetFileTime(sa, 2) > RZGetFileTime(sb, 2);
}

#pragma code_seg(".text$008D3BE2")
cFileTimeCompare::cFileTimeCompare(const cRZString &d) : dir(d)
{
}

#pragma code_seg(".text$008D5EC3")
void cDiskRadio::ShufflePlayList(cRZString &dir, std::list<cRZString> &items, int strategy)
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

#pragma code_seg()
