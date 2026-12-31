#ifndef SC4_CSC4LOTDEVELOPER_H
#define SC4_CSC4LOTDEVELOPER_H

// cSC4LotDeveloper: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4LotDeveloper.h"

class cSC4LotDeveloper : public cISC4LotDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006C3B80
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
