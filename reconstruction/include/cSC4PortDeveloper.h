#ifndef SC4_CSC4PORTDEVELOPER_H
#define SC4_CSC4PORTDEVELOPER_H

// cSC4PortDeveloper: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4PortDeveloper.h"

class cSC4PortDeveloper : public cISC4PortDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006E8FD0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
