#ifndef SC4_CIGZNAMESERVICE_H
#define SC4_CIGZNAMESERVICE_H

#include "gzcom.h"

class cRZString;

class cIGZNameService
{
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Register(const cRZString &name, uint32_t id);   // slot 3
};

#endif
