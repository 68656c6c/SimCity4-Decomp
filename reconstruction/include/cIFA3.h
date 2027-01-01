#ifndef SC4_CIFA3_H
#define SC4_CIFA3_H

#include "gzcom.h"

class cIFA3 : public cIGZUnknown
{
public:
	virtual bool BeginExecuteTag(cIGZUnknown *p, uint32_t clsid) = 0;
	virtual bool EndExecuteTag(cIGZUnknown *p, void *unused) = 0;
	virtual bool S5(uint32_t a, uint32_t b, uint32_t c) = 0;
};

#endif
