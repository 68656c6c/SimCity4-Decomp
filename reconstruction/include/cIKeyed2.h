#ifndef SC4_CIKEYED2_H
#define SC4_CIKEYED2_H

#include "gzcom.h"

class cIKeyed2
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void K3() = 0; virtual void K4() = 0; virtual void K5() = 0; virtual void K6() = 0;
	virtual void K7() = 0; virtual void K8() = 0; virtual void K9() = 0; virtual void K10() = 0;
	virtual void K11() = 0; virtual void K12() = 0; virtual void K13() = 0;
	virtual bool CloneQI(uint32_t iid, void **out) = 0;
};

#endif
