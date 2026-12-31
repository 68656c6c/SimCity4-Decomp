#ifndef SC4_CADVSTRING_H
#define SC4_CADVSTRING_H
// cADVString (SC4Advisors, SC4AdvisorsHelper.cpp; names/mac64_pairs.tsv): a cSLString whose key can come from the text of a script.
#include "cSLString.h"

class cADVString : public cSLString   // vtable 0x00A812F8
{
public:
	cADVString() {}
	cADVString(const char *text);            // 0x00417A30
	void FromScriptText(const char *text);   // 0x00417A00
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }
};

#endif
