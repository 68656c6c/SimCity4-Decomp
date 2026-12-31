#ifndef SC4_CSC4ADVICESUBJECT_H
#define SC4_CSC4ADVICESUBJECT_H
// cSC4AdviceSubject (clsid 0x6A26D049, interface 0x6A26D050; Mac: cSC4AdviceSubject):
// the place/object an advice is about. Layout: +0 cRZUnknown (vtable 0xA810E0), +8
// cIGZSerializable (vtable 0xA810C8), +0xC cISC4AdviceSubject (vtable 0xA81090).
// Vtable order of the interface: SetLocation, GetLocationX, GetLocationZ, HasLocation,
// SetObject, GetObject, GetData1, SetData1, GetData2, SetData2, Clone.
#include "cIGZSerializable.h"
#include "cISC4AdviceSubject.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"

class cIGZIStream;
class cIGZOStream;

class cSC4AdviceSubject : public cRZUnknown, public cIGZSerializable, public cISC4AdviceSubject
{
public:
	cSC4AdviceSubject() : mHasLocation(false), mData1(0) {}
	virtual ~cSC4AdviceSubject() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual void SetLocation(float x, float z);
	virtual float GetLocationX();
	virtual float GetLocationZ();
	virtual bool HasLocation();
	virtual bool SetObject(cIGZUnknown *object);
	virtual cIGZUnknown *GetObject();
	virtual uint32_t GetData1();
	virtual void SetData1(uint32_t value);
	virtual uint32_t GetData2();
	virtual void SetData2(uint32_t value);
	virtual bool Clone(cISC4AdviceSubject **out);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	void ClampLocation();      // 0x0040D050

protected:
	bool mHasLocation;                         // +0x10
	float mX;                                  // +0x14
	float mZ;                                  // +0x18
	uint32_t mData1;                            // +0x1C
	uint32_t mData2;                            // +0x20
	cRZAutoRefCount<cIGZUnknown> mObject;         // +0x24
};

#endif
