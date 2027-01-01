#ifndef SC4_CIDD583E2D_H
#define SC4_CIDD583E2D_H

#include <set>
#include "gzcom.h"

// The original's set<uint32_t> here is a different copy of the template from
// the one the game code uses; a distinct comparator gives it its own names.
struct cIdLess { bool operator()(uint32_t a, uint32_t b) const { return a < b; } };
typedef std::set<uint32_t, cIdLess> cIdSet;

// +0x18 interface: a set of ids
class cIDD583E2D : public cIGZUnknown
{
public:
	virtual cIdSet GetIds() = 0;
	virtual bool AddId(uint32_t id) = 0;
	virtual bool RemoveSource(uint32_t id) = 0;
	virtual bool ClearIds() = 0;
	virtual bool Changed() = 0;
};

#endif
