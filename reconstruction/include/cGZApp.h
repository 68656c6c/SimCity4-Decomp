#ifndef SC4_CGZAPP_H
#define SC4_CGZAPP_H
// cGZApp, from src/o1/cGZApp/GZApp2.cpp.
#include "gzcom.h"
#include "cIGZApp.h"
#include "cIGZSystemService.h"
#include "cRZString.h"
#include "cRZSystemService.h"

class cGZApp : public cRZSystemService, public cIGZApp
{
public:
	cGZApp(const char *moduleName);
	virtual ~cGZApp();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZSystemService *AsIGZSystemService();
	virtual bool AddApplicationService(cIGZSystemService *service);
	virtual const char *ModuleName();
	virtual bool PreFrameWorkInit();
	virtual bool PostFrameWorkInit();
	virtual bool GZRun();
	virtual bool PreFrameWorkShutdown();
	virtual cIGZFrameWork *FrameWork();
	virtual void AddDynamicLibrariesHere();
	virtual void AddCOMDirectorsHere();
	virtual void AddApplicationServicesHere();
	virtual bool LoadRegistry();

protected:
	cRZString moduleName;   // +0x20
};

#endif
