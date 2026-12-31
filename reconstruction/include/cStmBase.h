#ifndef SC4_CSTMBASE_H
#define SC4_CSTMBASE_H

#include "gzcom.h"

struct cStmBase
{
	cStmBase() : pad04(0), flag8(0) {}
	uint32_t pad04;
	uint32_t flag8;                      // +8
};

#endif
