#ifndef SC4_SC4QUADGRIDQUADRANT_H
#define SC4_SC4QUADGRIDQUADRANT_H
// SC4QuadGridQuadrant, from src/game/cSC43DRender/SUB12270351_007C7370_MU.cpp.
#include "gzcom.h"
#include <vector>
struct SC4QuadGridElement;

struct SC4QuadGridQuadrant
{
	std::vector<SC4QuadGridElement *> mElements;
	uint16_t mFlags;                   // +0x0C, 1: some element is drawable
};

#endif
