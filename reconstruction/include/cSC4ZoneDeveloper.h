#ifndef SC4_CSC4ZONEDEVELOPER_H
#define SC4_CSC4ZONEDEVELOPER_H

// cSC4ZoneDeveloper: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneDeveloper.h"

class cSC4ZoneDeveloper : public cISC4ZoneDeveloper, public cISC4LotManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00729EF0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
