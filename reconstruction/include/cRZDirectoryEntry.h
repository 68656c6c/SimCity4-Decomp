#ifndef SC4_CRZDIRECTORYENTRY_H
#define SC4_CRZDIRECTORYENTRY_H

#include "cRZString.h"

class cRZDirectory;

struct cRZDirectoryEntry
{
	cRZDirectoryEntry() : parent(NULL), flags(0) {}
	cRZDirectoryEntry(const cRZDirectoryEntry &o);   // 0x0091AEED

	cRZDirectory *parent;   // +0x00
	cRZString name;         // +0x04
	uint32_t flags;         // +0x18
};

#endif
