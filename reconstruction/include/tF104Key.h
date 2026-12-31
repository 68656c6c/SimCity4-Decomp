#ifndef SC4_TF104KEY_H
#define SC4_TF104KEY_H

#include "gzcom.h"

struct tF104Key
{
	tF104Key() {}
	tF104Key(const tF104Key &o) : type(o.type), group(o.group), instance(o.instance) {}
	bool operator==(tF104Key const &other) const;   // 0x0096D895
	uint32_t type, group, instance;
};

#endif
