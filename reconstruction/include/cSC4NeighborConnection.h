#ifndef SC4_CSC4NEIGHBORCONNECTION_H
#define SC4_CSC4NEIGHBORCONNECTION_H

// cSC4NeighborConnection: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4NeighborConnection.h"

class cSC4NeighborConnection : public cISC4NeighborConnection, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006CE000
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
