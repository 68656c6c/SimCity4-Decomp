#ifndef SC4_CGZPROPERTYITER_H
#define SC4_CGZPROPERTYITER_H

#include "cGZPropertyNode.h"

struct cGZPropertyIter
{
	cGZPropertyNode *node;
	cGZPropertyIter(cGZPropertyIter const &o) : node(o.node) {}
	cGZPropertyIter(cGZPropertyNode *n) : node(n) {}
	cGZPropertyIter operator++(int)
	{
		cGZPropertyIter t(*this);
		node = cGZPropertyNode::Increment(node);
		return t;
	}
};

#endif
