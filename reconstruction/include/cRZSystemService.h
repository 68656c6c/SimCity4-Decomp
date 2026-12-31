#ifndef SC4_CRZSYSTEMSERVICE_H
#define SC4_CRZSYSTEMSERVICE_H

#include "cIGZSystemService.h"
#include "cRZUnknown.h"

class cRZSystemService : public cIGZSystemService, public cRZUnknown
{
public:
	void Unknown949ADE();   // 0x00949ADE (name unknown)
public:
	cRZSystemService(uint32_t id, int32_t priority);   // 0x0091DE0F
	cRZSystemService(uint32_t id, int32_t priority, int32_t tickPriority);   // 0x0091DDCF
	virtual ~cRZSystemService();   // 0x0091DD53

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();   // 0x009297A0
	virtual uint32_t Release();   // 0x0091DD89

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t totalTickFrames);
	virtual bool OnIdle(uint32_t totalIdleFrames);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;        // +0x0C
	int32_t servicePriority;   // +0x10
	int32_t tickPriority;      // +0x14
	bool running;              // +0x18
};

#endif
