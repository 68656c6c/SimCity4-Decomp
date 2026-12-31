#ifndef SC4_CSC4GROWTHDEVELOPER_H
#define SC4_CSC4GROWTHDEVELOPER_H

// cSC4GrowthDeveloper: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4GrowthDeveloper.h"

class cSC4GrowthDeveloper : public cISC4GrowthDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006B37A0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
