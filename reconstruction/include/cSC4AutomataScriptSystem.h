#ifndef SC4_CSC4AUTOMATASCRIPTSYSTEM_H
#define SC4_CSC4AUTOMATASCRIPTSYSTEM_H

// cSC4AutomataScriptSystem: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4AutomataScriptSystem.h"

class cSC4AutomataScriptSystem : public cISC4AutomataScriptSystem, public cIGZMessageTarget2, public cIGZMessageTarget, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0051C2E0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
