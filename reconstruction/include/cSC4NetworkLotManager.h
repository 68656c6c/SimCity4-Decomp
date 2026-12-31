#ifndef SC4_CSC4NETWORKLOTMANAGER_H
#define SC4_CSC4NETWORKLOTMANAGER_H

// cSC4NetworkLotManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4NetworkLotManager.h"

class cSC4NetworkLotManager : public cISC4NetworkLotManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0060C760
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
