#ifndef SC4_CIFA2_H
#define SC4_CIFA2_H

#include "gzcom.h"

struct cIFA2 : public cIGZUnknown
{
public:
	virtual bool Attach(cIGZUnknown *p) = 0;
	virtual bool Detach2(cIGZUnknown *p, bool flag) = 0;
	virtual bool S5(uint32_t a, uint32_t b) = 0;
};

#endif
