#ifndef SC4_CSC4AUTOMATAMANAGER_H
#define SC4_CSC4AUTOMATAMANAGER_H

// cSC4AutomataManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4AutomataManager.h"

class cSC4AutomataManager : public cISC4AutomataManager, public cIGZMessageTarget, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00505480
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
