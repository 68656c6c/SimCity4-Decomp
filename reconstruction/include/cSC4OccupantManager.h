#ifndef SC4_CSC4OCCUPANTMANAGER_H
#define SC4_CSC4OCCUPANTMANAGER_H

// cSC4OccupantManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4OccupantManager.h"

class cSC4OccupantManager : public cISC4OccupantManager, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0049D910
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
