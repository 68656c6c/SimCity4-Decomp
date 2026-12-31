#ifndef SC4_CGZTHREADSERVICE_H
#define SC4_CGZTHREADSERVICE_H

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "gzcom.h"

class cThreadServiceState;

class cGZThreadService
{
public:
	cGZThreadService();   // 0x00985148

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t Slot3();
	virtual void Slot4();
	virtual bool Shutdown();
	virtual bool Start();
	virtual bool Stop();
	virtual void Slot8();
	virtual void SetField28(uint32_t value);
	virtual void Configure(cIGZString const &name, uint32_t first, uint32_t second);
	virtual bool IsRunning();
	virtual bool GetName(cIGZString &out);
	virtual uint32_t Slot13();
	virtual ~cGZThreadService();   // 0x0098518D

	bool PostChangeMessage();                          // 0x009851F9
	static unsigned __stdcall ThreadMain(void *service);   // 0x009852AF

protected:
	uint32_t refCount;                          // +0x04
	cRZString name;                             // +0x08
	uint32_t field1C;                           // +0x1C
	uint32_t field20;                           // +0x20
	cRZAutoRefCount<cIGZUnknown> owner;         // +0x24
	uint32_t field28;                           // +0x28
	cThreadServiceState *state;                 // +0x2C
};

#endif
