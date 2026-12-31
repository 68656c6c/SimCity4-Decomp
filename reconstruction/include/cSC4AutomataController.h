#ifndef SC4_CSC4AUTOMATACONTROLLER_H
#define SC4_CSC4AUTOMATACONTROLLER_H

// cSC4AutomataController: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4AutomataController.h"

class cSC4AutomataController : public cISC4AutomataController, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00514F60
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
