#ifndef SC4_CBDDA72DDTRIPLE_H
#define SC4_CBDDA72DDTRIPLE_H

#include "gzcom.h"

struct cBDDA72DDTriple
{
	cBDDA72DDTriple() : a(0), b(0), c(0) {}
	cBDDA72DDTriple &operator=(const cBDDA72DDTriple &o)
	{
		a = o.a;
		b = o.b;
		c = o.c;
		return *this;
	}
	int32_t a, b, c;
};

#endif
