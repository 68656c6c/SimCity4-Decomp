#ifndef SC4_THASHITERATOR_H
#define SC4_THASHITERATOR_H

struct tHashIterator
{
	tHashIterator &operator++();   // 0x0096F5B7
	tHashIterator() {}
	tHashIterator(void *node, void *table) : node(node), table(table) {}
	tHashIterator(const tHashIterator &o) : node(o.node), table(o.table) {}
	void *node;
	void *table;
};

#endif
