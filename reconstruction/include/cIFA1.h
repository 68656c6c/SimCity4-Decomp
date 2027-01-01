#ifndef SC4_CIFA1_H
#define SC4_CIFA1_H

#include "gzcom.h"

struct cIFA1 : public cIGZUnknown
{
public:
	virtual bool SetLegacyParent(uint32_t arg) = 0;
	virtual bool SetLegacyWinProc(cIGZUnknown *p) = 0;
};

#endif
