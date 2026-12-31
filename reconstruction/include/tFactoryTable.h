#ifndef SC4_TFACTORYTABLE_H
#define SC4_TFACTORYTABLE_H

#include "gzcom.h"
#include "tFactoryIterator.h"

struct tFactoryNode;
struct tPair;

class tFactoryTable
{
public:
	void beginTo(tFactoryIterator *out);                 // 0x0097C081
	tFactoryTable();                          // 0x00969AD5
	~tFactoryTable();                         // 0x0099784E
	tFactoryNode *Find(const uint32_t &id);   // 0x00968CD9
	tFactoryIterator Insert(const tPair &pair);  // 0x0097420D
	void Erase(tFactoryIterator it);          // 0x0092DC3A
	tFactoryIterator begin();                 // 0x0097C081
	void Clear();                             // 0x0097C1A2
	uint32_t storage[4];
	uint32_t count;                           // +0x10
};

#endif
