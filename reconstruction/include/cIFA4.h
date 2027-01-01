#ifndef SC4_CIFA4_H
#define SC4_CIFA4_H

#include "gzcom.h"

struct cPropBag;

class cIFA4 : public cIGZUnknown
{
public:
	virtual bool ScriptTag(cIGZUnknown *target, uint32_t op, cPropBag *bag) = 0;
};

#endif
