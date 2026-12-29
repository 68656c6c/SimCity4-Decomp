// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"

// (the value slots used here; each type has GetVal(), GetVal(&) and SetVal)
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
	virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
	virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void SetValUint8(uint8_t value) = 0;     // slot 14
	virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
	virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual void Slot24() = 0; virtual void Slot25() = 0;
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual void Slot27() = 0; virtual void Slot28() = 0;
	virtual void SetValSint32(int32_t value) = 0;    // slot 29
};

class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
	virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
	virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
	virtual void Slot12(); virtual void Slot13();
	virtual void SetValUint8(uint8_t value);
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
	virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
	virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
	virtual void Slot24(); virtual void Slot25();
	virtual void SetValUint32(uint32_t value);
	virtual void Slot27(); virtual void Slot28();
	virtual void SetValSint32(int32_t value);
private:
	uint8_t data[0x14 - 4];
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

// (cRZSysServPtr, under a name of its own as elsewhere: these calls go to the
// game-code copies of its constructors and of its destructor, 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

// ---- cGZWinKeyAccelerator (class 0x42E967BE, interface 0xE2C1B3C4; vtable 0xAE3770)
class cIGZMsgSrvF31 : public cIGZUnknown
{
public:
	virtual bool PostMsg(const cGZMessage *msg) = 0;   // slot 3 (name inferred)
};

struct cPairF31
{
	uint32_t first;
	cGZMessage second;
	cPairF31(const uint32_t &k, const cGZMessage &m);   // 0x0098427B
};
struct cInsRetF31
{
	void *it;
	bool ok;
	cInsRetF31() {}
};
struct cMapF31
{
	cInsRetF31 insert(const cPairF31 &v);   // 0x009844AB
};

class cGZWinKeyAcceleratorF31 : public cIGZUnknown
{
public:
	cGZWinKeyAcceleratorF31();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool RegisterAcceleratorMsg(uint32_t keyCode, const cGZMessage &msg);
	virtual bool RegisterAccelerator(uint32_t keyCode, uint32_t messageID);
	virtual bool UnregisterAccelerator(uint32_t keyCode);
	virtual bool IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp);
	virtual bool TestKey(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &out);
	virtual bool TestKeyID(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID);
	virtual bool TestMsg(const cGZMessage &input, cGZMessage &out);
	virtual bool TestMsgID(const cGZMessage &input, uint32_t &messageID);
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

typedef cRZSysServPtrGame<cIGZMsgSrvF31, 0xC1085722, 0x64063387> MsgSrvPtrF31;

#pragma code_seg(".text$009D5CEB")
bool cGZWinKeyAcceleratorF31::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xE2C1B3C4)
		goto ok;
	if (iid == 1)
	{
ok:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
