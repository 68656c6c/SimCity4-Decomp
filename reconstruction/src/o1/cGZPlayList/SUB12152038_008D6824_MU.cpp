// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio, cRZDiskRadioStation, cGZPlayList_008D6824).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

// one playlist entry (Mac: cGZPlayListEntry_008D6824): title, path, length
class cGZPlayListEntry_008D6824
{
public:
	cGZPlayListEntry_008D6824(const cGZPlayListEntry_008D6824 &o);                          // 0x008D3C38
	cGZPlayListEntry_008D6824(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry_008D6824 &operator=(const cGZPlayListEntry_008D6824 &o);               // 0x008D50DB
	// (implicit destructor; its out-of-line copy is 0x0091C947)
	cRZString title;
	cRZString path;
	uint32_t length;
};

// playlist path / line helpers (the Mac names: cGZPlayList_008D6824::_FindNotOneOf ...)
class cGZPlayList_008D6824
{
public:
	cGZPlayList_008D6824();    // 0x008D569F
	~cGZPlayList_008D6824();   // 0x008D56C8
	bool ParseExtM3UFormat_008D6824();   // 0x008D64E3
	bool ParseM3UFormat_008D6824();      // 0x008D66C9
	bool ParsePLSFormat();      // 0x008D6824
	bool Open(const cIGZString &file);   // 0x008D6B22
	bool FindNotOneOf_008D6824(cRZString &s, cRZString &set, uint32_t *pos);       // 0x008D5F5B
	bool FindOneOf_008D6824(cRZString &s, cRZString &set, uint32_t *pos);          // 0x008D5FDC
	bool GrabSegment_008D6824(cRZString &s, cRZString &out, uint32_t start);       // 0x008D6056
	bool StripEndSegment_008D6824(cRZString &s);                                   // 0x008D60C4
	bool IsSpec_008D6824(cRZString &s, cRZString &out);                            // 0x008D6123
	void AddNextPathSegment_008D6824(cRZString &s, cRZString &out);                // 0x008D6196
	bool GetLine_008D6824(cRZString &src, cRZString &out);                         // 0x008D6258
	bool MakeAbsolutePath_008D6824(cRZString &base, cRZString &rel, cRZString &out);   // 0x008D6352

	std::vector<cGZPlayListEntry_008D6824> entries;   // +0x00
	cRZString path;                          // +0x0C
	cRZString dir;                           // +0x20
	cRZString text;                          // +0x34
};

// NM 008D6824 cGZPlayList_008D6824::ParsePLSFormat: [playlist] .ini style: FileN= / TitleN= / LengthN= triples until NumberOfEntries=; draft, flow approximate
#pragma code_seg()

#pragma code_seg(".text$008D6824")
bool cGZPlayList_008D6824::ParsePLSFormat()
{
    int count = 0;
    cRZString line;
    if (!GetLine_008D6824(text, line))
        return true;
    while (true)
    {
        if (line.BeginsWith("NumberOfEntries", 15))
            break;
        if (!line.BeginsWith("File", 4))
        {
            if (!GetLine_008D6824(text, line))
                return false;
            continue;
        }
        line.Erase(0, line.Find("=", 0, true) + 1);
        cRZString next;
        cRZString title;
        if (!GetLine_008D6824(text, title))
            return false;
        if (title.BeginsWith("Title", 5))
            title.Erase(0, title.Find("=", 0, true) + 1);
        else
            next = title;
        cRZString lenLine;
        int length = 0;
        if (next.Strlen() == 0)
        {
            if (!GetLine_008D6824(text, lenLine))
                return false;
            if (lenLine.BeginsWith("Length", 6))
                lenLine.Erase(0, lenLine.Find("=", 0, true) + 1);
            else
                next = lenLine;
            length = atoi(lenLine.ToChar());
        }
        while (next.Strlen() == 0)
        {
            if (!GetLine_008D6824(text, next))
                return false;
            if (line.BeginsWith("File", 4))
                break;
        }
        MakeAbsolutePath_008D6824(dir, line, line);
        entries.push_back(cGZPlayListEntry_008D6824(length, title, line));
        ++count;
        line = next;
    }
    line.Erase(0, 16);
    return count == atoi(line.ToChar());
}
#pragma code_seg()
// submitted: noratheexplora
