#ifndef SC4_CSC4CITYSITUATIONMANAGER_H
#define SC4_CSC4CITYSITUATIONMANAGER_H

// cSC4CitySituationManager: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cIGZWinProc.h"
#include "cISC4CitySituationManager.h"

class cSC4CitySituationManager : public cISC4CitySituationManager, public cIGZMessageTarget2, public cIGZMessageTarget, public cIGZSerializable, public cIGZWinProc
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005246B0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
