#ifndef SC4_CSC4NEIGHBORDEAL_H
#define SC4_CSC4NEIGHBORDEAL_H

// cSC4NeighborDeal: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4NeighborDeal.h"
#include "cSCPropertyHolder.h"

class cSC4NeighborDeal : public cISC4NeighborDeal, public cIGZSerializable, public cSCPropertyHolder
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006CE260
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
