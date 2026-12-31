#ifndef SC4_CGZPROPERTYHEADER_H
#define SC4_CGZPROPERTYHEADER_H

#include "gzcom.h"

struct cGZPropertyHeader
{
	uint32_t id;
	uint16_t type;
	uint16_t count;
};

#endif
