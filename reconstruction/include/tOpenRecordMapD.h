#ifndef SC4_TOPENRECORDMAPD_H
#define SC4_TOPENRECORDMAPD_H

#include "cGZPersistResourceKey.h"
#include "tMapInsRes.h"
#include "tMapIterator.h"

struct tOpenPairIns;

class tOpenRecordMapD
{
public:
	tMapInsRes Insert(const struct tOpenPairIns &value); // 0x0096F5CD
	tOpenRecordMapD();                                       // 0x0096F57B
	~tOpenRecordMapD();                                      // 0x0096F0FF
	void *FindNode(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	void Erase(tMapIterator it);                            // 0x00927CF8
	tMapIterator find(const cGZPersistResourceKey &key) { tMapIterator it; it.node = FindNode(key); return it; }
	tMapIterator end() { tMapIterator it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

#endif
