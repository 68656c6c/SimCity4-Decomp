#ifndef SC4_CSLSTRING_H
#define SC4_CSLSTRING_H
// cSLString (SC4Lib, SLString.cpp): a string that a text resource gives; it keeps the key of that resource.

#include "cRZString.h"

struct cGZPersistResourceKey;

class cSLString : public cRZString
{
public:
	cSLString();                  // 0x00603000 (vtable 0xA85478)
	cSLString(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	bool Load(bool convert, char encoding);   // 0x00603300
	void GetKey(cGZPersistResourceKey &key) const;   // 0x00602F70
	uint32_t type, group, instance;   // +0x14; type is 0x2026960B
};

#endif
