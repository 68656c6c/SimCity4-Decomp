#ifndef SC4_CGZWINKEYACCELERATORF31_H
#define SC4_CGZWINKEYACCELERATORF31_H
// cGZWinKeyAcceleratorF31, from src/o1/cRZWinKeyAccelerator/GZWinKeyAccelerator.cpp
// The original name is cRZWinKeyAccelerator (vtable 0x00AE3770); the suffix F31 is ours.

#include <map>
#include "gzcom.h"
#include "cGZMessage.h"
#include "cIGZWinKeyAccelerator.h"

class cIGZMsgSrvF31;

class cGZWinKeyAcceleratorF31 : public cIGZWinKeyAccelerator
{
public:
	cGZWinKeyAcceleratorF31();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool RegisterAccelerator(uint32_t keyCode, const cGZMessage &msg);
	virtual bool RegisterAccelerator(uint32_t keyCode, uint32_t messageID);
	virtual bool UnregisterAccelerator(uint32_t keyCode);
	virtual bool IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp);
	virtual bool TestForAccelerator(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &out);
	virtual bool TestForAccelerator(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID);
	virtual bool TestForAccelerator(const cGZMessage &input, cGZMessage &out);
	virtual bool TestForAccelerator(const cGZMessage &input, uint32_t &messageID);
	virtual uint32_t GetKeysForAccelerator(uint32_t messageID, uint32_t *outKeys, uint32_t &len);
	virtual bool ProcessAccelerator(const cGZMessage &data);
	virtual ~cGZWinKeyAcceleratorF31();

	void SelfDestroy();   // 0x009D5D10

protected:
	uint32_t refCount;     // +4
	bool initialized;      // +8
	std::map<uint32_t, cGZMessage> accel;   // +0xC
	cIGZMsgSrvF31 *service;   // +0x18
};

#endif
