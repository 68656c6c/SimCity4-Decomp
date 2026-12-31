#ifndef SC4_CISNDCHILD_H
#define SC4_CISNDCHILD_H

#include "gzcom.h"

// a child backend of the dispatcher
class cISndChild : public cIGZUnknown
{
public:
	virtual void SetVolume(uint32_t volume) = 0;   // +0x0C
};

#endif
