#ifndef SC4_CGZPLAYLISTENTRY_H
#define SC4_CGZPLAYLISTENTRY_H

#include "cRZString.h"

// one playlist entry (Mac: cGZPlayListEntry): title, path, length
class cGZPlayListEntry
{
public:
	cGZPlayListEntry(const cGZPlayListEntry &o);                          // 0x008D3C38
	cGZPlayListEntry(uint32_t length, const cIGZString &title, const cIGZString &path);   // 0x008D6171
	cGZPlayListEntry &operator=(const cGZPlayListEntry &o);               // 0x008D50DB
	// (no user destructor: the implicit one is inlined here; its out-of-line copy is 0x0091C947)
	cRZString title;
	cRZString path;
	uint32_t length;
};

#endif
