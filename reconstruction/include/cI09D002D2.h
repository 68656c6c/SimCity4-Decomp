#ifndef SC4_CI09D002D2_H
#define SC4_CI09D002D2_H

#include "gzcom.h"

class cISndObj28;

class cI09D002D2 : public cIGZUnknown
{
public:
	virtual bool SetObject2C(cIGZUnknown *object, uint32_t) = 0;
	virtual cISndObj28 *GetObject28() = 0;
};

#endif
