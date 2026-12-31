#ifndef SC4_CADTREE_H
#define SC4_CADTREE_H

#include "cAdIns.h"

struct cAdPair;
class cRZString;

struct cAdTree { cAdTree(); void *header; unsigned char rest[8]; ~cAdTree(); void Clear(); void *Find(const cRZString &key); cAdIns Insert(const cAdPair &p); };

#endif
