#ifndef SC4_CHASHITERW_H
#define SC4_CHASHITERW_H
// The name is ours.

struct cHashNodeW;

struct cHashIterW
{
	cHashNodeW *cur;
	void *table;
	cHashIterW &Next();   // 0x009DBC2D
};

#endif
