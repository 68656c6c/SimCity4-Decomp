#ifndef SC4_CBDD9D7A5BASE_H
#define SC4_CBDD9D7A5BASE_H

#include "gzcom.h"

class cIGZString;

class cBDD9D7A5Base
{
public:
	cBDD9D7A5Base();
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void IsFileNameValid(cIGZString *name);
	virtual bool Unknown04(cIGZString *name, int32_t *out);
	virtual bool Unknown05(uint32_t);
	virtual void Unknown06(uint32_t);
	virtual ~cBDD9D7A5Base();
private:
	uint32_t value04;
	bool flag08;
	bool flag09;
	uint32_t value0C;
};

#endif
