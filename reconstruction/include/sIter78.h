#ifndef SC4_SITER78_H
#define SC4_SITER78_H

struct sNode78;

struct sIter78
{
	sNode78 *n;
	sIter78(sNode78 *x) : n(x) {}
	sIter78(const sIter78 &o) : n(o.n) {}
};

#endif
