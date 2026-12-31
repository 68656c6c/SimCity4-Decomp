#ifndef SC4_TCOMPRESSEDVALUETABLE_H
#define SC4_TCOMPRESSEDVALUETABLE_H

#include "gzcom.h"
#include "tHashIterator.h"
#include "tPairResult.h"

struct cGZPersistResourceKey;
struct tCompressedPair;

struct tCompressedValueTable
{
	tPairResult Insert(const tCompressedPair &value);       // 0x0097C51A
	void EraseKey(const cGZPersistResourceKey &key);        // 0x0097E4B6
	tCompressedValueTable();                                // 0x00969AD5
	~tCompressedValueTable();                               // 0x0099784E
	void Clear();                                           // 0x0097C1A2
	tHashIterator begin();                                  // 0x0097C081
	tHashIterator find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator end() { return tHashIterator(NULL, this); }
	uint32_t storage[5];
};

#endif
