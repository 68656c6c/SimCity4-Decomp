#ifndef SC4_CSC4DISPATCHMANAGER_H
#define SC4_CSC4DISPATCHMANAGER_H

// cSC4DispatchManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4DispatchManager.h"

class cSC4DispatchManager : public cISC4DispatchManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004695B0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
