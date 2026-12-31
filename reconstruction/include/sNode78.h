#ifndef SC4_SNODE78_H
#define SC4_SNODE78_H

#include "gzcom.h"

struct sNode78
{
	uint32_t color;
	sNode78 *parent;
	sNode78 *left;
	sNode78 *right;
	uint32_t key;
	void *value;
};

#endif
