// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio_008D66C9, cRZDiskRadioStation_008D66C9, cGZPlayList_008D66C9).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

// one playlist entry (Mac: cGZPlayListEntry_008D66C9): title, path, length
class cGZPlayListEntry_008D66C9
{
public:
	cGZPlayListEntry_008D66C9(const cGZPlayListEntry_008D66C9 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D66C9(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry_008D66C9 &operator=(const cGZPlayListEntry_008D66C9 &o);               // 0x008D50DB
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList_008D66C9::_FindNotOneOf ...)
class cGZPlayList_008D66C9
{
public:
	cGZPlayList_008D66C9();    // 0x008D569F
	~cGZPlayList_008D66C9();   // 0x008D56C8
	bool ParseExtM3UFormat_008D66C9();   // 0x008D64E3
	bool ParseM3UFormat();      // 0x008D66C9
	bool ParsePLSFormat_008D66C9();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf_008D66C9(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf_008D66C9(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment_008D66C9(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment_008D66C9(cRZString &s);                                   // 0x008D60C4
	bool IsSpec_008D66C9(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment_008D66C9(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine_008D66C9(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath_008D66C9(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry_008D66C9> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};

void RZPathFileName_008D66C9(cRZString *path, cRZString *name, int flag);   // 0x0091A93D (cdecl)

// the object at +0x40 of a disk station is its song

#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D66C9")
bool cGZPlayList_008D66C9::ParseM3UFormat()
{
    for (;;)
    {
        cRZString line;
        if (!GetLine_008D66C9(text, line))
        {
            return true;
        }
        if (line.Find(":", 0, true) == 0 && line.Find("\\\\", 0, true) == 0)
        {
            line = path + line;
        }
        cRZString title;
        RZPathFileName_008D66C9(&line, &title, 0);
        MakeAbsolutePath_008D66C9(dir, line, line);
        entries.push_back(cGZPlayListEntry_008D66C9(0, title, line));
    }
}
#pragma code_seg()
// submitted: e5-b; model claude-fable-5-2
