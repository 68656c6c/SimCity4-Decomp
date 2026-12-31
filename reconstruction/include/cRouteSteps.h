#ifndef SC4_CROUTESTEPS_H
#define SC4_CROUTESTEPS_H

#include <vector>
#include "gzcom.h"

// Steps along a route; the copy constructor is the shared one at 0x00459E80.
struct cRouteSteps : std::vector<uint8_t>
{
	cRouteSteps() {}
	cRouteSteps(const cRouteSteps &other);
};

#endif
