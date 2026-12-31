#ifndef SC4_TOPENRECORDMAP_H
#define SC4_TOPENRECORDMAP_H

#include "gzcom.h"
#include "tMapIter.h"

struct cGZPersistResourceKey;
struct tRecNode;

class tOpenRecordMap
{
public:
	tOpenRecordMap();    // 0x0097B2E8
	~tOpenRecordMap();   // 0x0097AE66
	tRecNode *FindNode(const cGZPersistResourceKey &key);   // 0x0097989F
	void EraseNode(tMapIter pos);                             // 0x0097ABA4
	void Clear();                                             // 0x0097AC6A
	void EraseSubtree(tRecNode *root);                        // 0x0097ABE1
	tRecNode *header;
	uint32_t size;
	uint32_t pad;
};

#endif
