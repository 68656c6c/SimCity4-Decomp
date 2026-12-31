#ifndef SC4_CGZPROPERTYNODE_H
#define SC4_CGZPROPERTYNODE_H

#include "gzcom.h"

class cGZPropertyArray;

struct cGZPropertyNode
{
	int color;
	cGZPropertyNode *parent, *left, *right;
	uint32_t key;
	cGZPropertyArray *value;
	static cGZPropertyNode *Increment(cGZPropertyNode *node);   // 0x0040D4C0
};

#endif
