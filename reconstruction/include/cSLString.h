#ifndef SC4_CSLSTRING_H
#define SC4_CSLSTRING_H
// cSLString (SC4Lib, SLString.cpp): a string that a text resource gives; it keeps the key of that resource.

#include "cRZString.h"

struct sTextKey;

class cSLString : public cRZString
{
public:
	cSLString(const char *s);     // 0x00417A30, which stores the vtable 0x00A812F8: it is the constructor of the derived class, cTextRef in cSC4Advisor.h
	cSLString(uint32_t group, uint32_t instance, bool flag);   // 0x00603580
	void GetKey(sTextKey *key) const;   // 0x00602F70
	bool Load(bool convert, bool encoding);   // 0x00603300
	cSLString();   // 0x00603000
	uint32_t type, group, instance;   // +0x14; type is 0x2026960B
};

#endif
