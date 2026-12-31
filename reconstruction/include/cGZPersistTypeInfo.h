#ifndef SC4_CGZPERSISTTYPEINFO_H
#define SC4_CGZPERSISTTYPEINFO_H

#include "cIGZString.h"
#include "cRZAutoRefCount.h"

struct cGZPersistTypeInfo
{
	cRZAutoRefCount<cIGZString> name;
	uint32_t clsid;
	uint32_t data;
};

#endif
