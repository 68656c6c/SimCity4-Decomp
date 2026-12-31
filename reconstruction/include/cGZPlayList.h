#ifndef SC4_CGZPLAYLIST_H
#define SC4_CGZPLAYLIST_H

#include <vector>
#include "cGZPlayListEntry.h"
#include "cRZString.h"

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

#endif
