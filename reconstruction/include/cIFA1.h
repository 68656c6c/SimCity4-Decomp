#ifndef SC4_CIFA1_H
#define SC4_CIFA1_H

#include "gzcom.h"

struct cIFA1 : public cIGZUnknown
{
public:
	virtual bool Init(uint32_t arg) = 0;
	virtual bool SetRef58(cIGZUnknown *p) = 0;
};

#endif
