#ifndef SC4_CSC4LIGHTINGMANAGER_H
#define SC4_CSC4LIGHTINGMANAGER_H

// cSC4LightingManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cISC4LightingManager.h"

class cSC4LightingManager : public cISC4LightingManager, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007D65E0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
