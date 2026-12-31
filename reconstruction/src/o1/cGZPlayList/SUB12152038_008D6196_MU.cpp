// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio_008D6196, cRZDiskRadioStation_008D6196, cGZPlayList_008D6196).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

// one playlist entry (Mac: cGZPlayListEntry_008D6196): title, path, length
class cGZPlayListEntry_008D6196
{
public:
	cGZPlayListEntry_008D6196(const cGZPlayListEntry_008D6196 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D6196(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry_008D6196 &operator=(const cGZPlayListEntry_008D6196 &o);               // 0x008D50DB
	~cGZPlayListEntry_008D6196();                                                  // 0x0091C947
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList_008D6196::_FindNotOneOf ...)
class cGZPlayList_008D6196
{
public:
	cGZPlayList_008D6196();    // 0x008D569F
	~cGZPlayList_008D6196();   // 0x008D56C8
	bool ParseExtM3UFormat_008D6196();   // 0x008D64E3
	bool ParseM3UFormat_008D6196();      // 0x008D66C9
	bool ParsePLSFormat_008D6196();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf_008D6196(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf_008D6196(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment_008D6196(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment_008D6196(cRZString &s);                                   // 0x008D60C4
	bool IsSpec_008D6196(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine_008D6196(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath_008D6196(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry_008D6196> entries;   // +0x00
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
#pragma code_seg(".text$008D6196")
void cGZPlayList_008D6196::AddNextPathSegment(cRZString &s, cRZString &out)
{
	cRZString seg;
	if (!GrabSegment_008D6196(s, seg, 0))
		return;
	if (seg.BeginsWith(".", 1))
	{
		const char *p = seg.ToChar();
		const char *e = p + seg.Strlen();
		int n = 0;
		while (p < e)
		{
			if (*p++ != '.')
				break;
			++n;
		}
		--n;
		if (n != 0)
		{
			int k = n;
			do
				StripEndSegment_008D6196(out);
			while (--k);
		}
	}
	else
		out.Append(seg);
}

#pragma code_seg()
// submitted: noratheexplora
