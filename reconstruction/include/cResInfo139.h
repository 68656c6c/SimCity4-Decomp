#ifndef SC4_CRESINFO139_H
#define SC4_CRESINFO139_H

#include <vector>
#include "cIGZIStream.h"
#include "cIGZPersistResource2.h"
#include "cIGZPersistSerializableReferent.h"
#include "cRZAutoRefCount.h"

// one entry of the stack of resources being read
struct cResInfo139
{
	std::vector<cRZAutoRefCount<cIGZPersistResource2> > deps;                  // +0x00
	std::vector<cRZAutoRefCount<cIGZPersistSerializableReferent> > objs;       // +0x0C
	cRZAutoRefCount<cIGZIStream> stream;                                       // +0x18
	cResInfo139(cIGZIStream *s);   // 0x009831C8
};

#endif
