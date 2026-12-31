#ifndef SC4_CSC4LINEITEM_H
#define SC4_CSC4LINEITEM_H

// cSC4LineItem: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4LineItem.h"

class cSC4LineItem : public cISC4LineItem, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006A97D0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
