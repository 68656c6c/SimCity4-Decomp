#ifndef SC4_TFACTORYITERATOR_H
#define SC4_TFACTORYITERATOR_H

struct tFactoryNode;

struct tFactoryIterator
{
	tFactoryNode *node;
	void *table;
	tFactoryIterator() {}
	void Increment();   // 0x00969127
};

#endif
