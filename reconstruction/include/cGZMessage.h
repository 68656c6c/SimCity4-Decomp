#ifndef SC4_CGZMESSAGE_H
#define SC4_CGZMESSAGE_H
// cGZMessage: a window message (16 bytes): type and three data words. The field names are ours.
#include "gzcom.h"

struct cGZMessage
{
	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

#endif
