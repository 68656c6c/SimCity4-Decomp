#ifndef SC4_CSC4DISASTERMANAGER_H
#define SC4_CSC4DISASTERMANAGER_H
// cSC4DisasterManager, from src/game/_unsorted/SUB12270351_0057B980_MU.cpp.
#include "gzcom.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cISC4DisasterManager.h"
#include "cRZUnknown.h"
#include <list>

class cSC4DisasterManager : public cRZUnknown, public cISC4DisasterManager, public cIGZMessageTarget2
{
public:
	cSC4DisasterManager();   // 0x00578160
	virtual ~cSC4DisasterManager();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x18();
	virtual void vfn_0x1C();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool AddInstanceToList(cISC4DisasterInstance *pInstance);
	virtual bool RemoveInstanceFromList(cISC4DisasterInstance *pInstance);
	virtual int32_t GetActiveInstanceCount();
	virtual const std::list<cISC4DisasterInstance *> *GetInstances();
	virtual bool DoMessage(cIGZMessage2 *message);

protected:
	bool field_0x10;
	std::list<cIGZUnknown *> mInstances;   // +0x14
	bool field_0x18;
	void *list_0x1c;
	void *list_0x20;
};

#endif
