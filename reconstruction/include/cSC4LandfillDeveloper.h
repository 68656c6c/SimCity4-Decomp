#ifndef SC4_CSC4LANDFILLDEVELOPER_H
#define SC4_CSC4LANDFILLDEVELOPER_H

// cSC4LandfillDeveloper: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4LandfillDeveloper.h"

class cSC4LandfillDeveloper : public cISC4LandfillDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006B8B20
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
