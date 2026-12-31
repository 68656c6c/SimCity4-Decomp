#ifndef SC4_CSC4PROPMANAGER_H
#define SC4_CSC4PROPMANAGER_H

// cSC4PropManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4PropManager.h"

class cSC4PropManager : public cISC4PropManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004A1D30
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
