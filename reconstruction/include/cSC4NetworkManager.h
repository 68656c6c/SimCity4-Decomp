#ifndef SC4_CSC4NETWORKMANAGER_H
#define SC4_CSC4NETWORKMANAGER_H

// cSC4NetworkManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4NetworkManager.h"

class cSC4NetworkManager : public cISC4NetworkManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00610750
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
