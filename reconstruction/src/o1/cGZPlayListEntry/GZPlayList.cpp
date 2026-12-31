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
#include "cGZPlayList.h"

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
