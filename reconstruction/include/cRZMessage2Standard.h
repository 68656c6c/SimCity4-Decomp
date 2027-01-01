#ifndef SC4_CRZMESSAGE2STANDARD_H
#define SC4_CRZMESSAGE2STANDARD_H
// cRZMessage2Standard: the framework's general-purpose message (type, four data words, and optional string, object and serializable
// attachments). Method order follows Scion; the attachments are smart pointers, and messages come from a pool guarded by a critical section.

#include "cIGZMessage2Standard.h"
#include "cIGZSerializable.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "gzcom.h"

class cRZMessage2Standard : public cIGZMessage2Standard
{
public:
	cRZMessage2Standard* Construct();
	cRZMessage2Standard* Ctor();
	cRZMessage2Standard();   // 0x009134D6
	virtual ~cRZMessage2Standard();

	static void *operator new(unsigned int size);   // 0x009133DA
	static void operator delete(void *p);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(const cIGZMessage2 &other) const;
	virtual bool operator<(const cIGZMessage2 &other) const;

	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr) const;
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown() const;
	virtual void SetIGZUnknown(cIGZUnknown *unknown);
	virtual bool GetHasExtra() const;
	virtual bool GetExtra(uint32_t iid, void **outPtr) const;
	virtual void SetExtra(cIGZSerializable *extra);

protected:
	uint32_t refCount;
	uint8_t hasType : 1;
	uint8_t hasData1 : 1;
	uint8_t hasData2 : 1;
	uint8_t hasData3 : 1;
	uint8_t hasData4 : 1;
	uint8_t hasExtra : 1;
	uint8_t hasString : 1;
	uint8_t hasUnknown : 1;
	uint32_t type;
	void *data1;
	void *data2;
	void *data3;
	void *data4;
	cRZAutoRefCount<cIGZString> str;
	cRZAutoRefCount<cIGZUnknown> unknown;
	cRZAutoRefCount<cIGZSerializable> extra;
};

#endif
