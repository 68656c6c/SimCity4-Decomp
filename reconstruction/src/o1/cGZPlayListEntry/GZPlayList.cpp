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

// one playlist entry (Mac: cGZPlayListEntry): title, path, length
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

// playlist path / line helpers (the Mac names: cGZPlayList::_FindNotOneOf ...)
class cGZPlayList
{
public:
	cGZPlayList();    // 0x008D569F
	~cGZPlayList();   // 0x008D56C8
	bool ParseExtM3UFormat();   // 0x008D64E3
	bool ParseM3UFormat();      // 0x008D66C9
	bool ParsePLSFormat();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment(cRZString &s);                                   // 0x008D60C4
	bool IsSpec(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};

// the object at +0x40 of a disk station is its song
#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D3C38")
cGZPlayListEntry::cGZPlayListEntry(const cGZPlayListEntry &o) : title(o.title), path(o.path), length(o.length)
{
}

#pragma code_seg(".text$008D50DB")
cGZPlayListEntry &cGZPlayListEntry::operator=(const cGZPlayListEntry &o)
{
	title = o.title;
	path = o.path;
	length = o.length;
	return *this;
}

#pragma code_seg(".text$008D6171")
cGZPlayListEntry::cGZPlayListEntry(uint32_t len, const cIGZString &t, const cIGZString &p) : title(t), path(p), length(len)
{
}

#pragma code_seg(".text$008D569F")
cGZPlayList::cGZPlayList()
{
}

#pragma code_seg(".text$008D56C8")
cGZPlayList::~cGZPlayList()
{
}

#pragma code_seg()
