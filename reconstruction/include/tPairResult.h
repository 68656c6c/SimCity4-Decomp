#ifndef SC4_TPAIRRESULT_H
#define SC4_TPAIRRESULT_H

struct tPairResult
{
	tPairResult();
	void *node;
	void *table;
	bool inserted;
};

#endif
