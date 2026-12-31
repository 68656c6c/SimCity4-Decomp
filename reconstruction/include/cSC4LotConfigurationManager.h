#ifndef SC4_CSC4LOTCONFIGURATIONMANAGER_H
#define SC4_CSC4LOTCONFIGURATIONMANAGER_H

// cSC4LotConfigurationManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4LotConfigurationManager.h"

class cSC4LotConfigurationManager : public cISC4LotConfigurationManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004896A0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
