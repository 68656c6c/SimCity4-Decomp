#ifndef SC4_CGZPERSISTDBRECORD_H
#define SC4_CGZPERSISTDBRECORD_H

#include "cIGZPersistDBRecord.h"
#include "cGZPersistResourceKey.h"

class cIGZPersistDBSegment;

class cGZPersistDBRecord : public cIGZPersistDBRecord
{
public:
	cGZPersistDBRecord(cGZPersistResourceKey const &key, cIGZPersistDBSegment *segment);   // 0x00975C77
	cGZPersistDBRecord(cIGZPersistDBSegment *segment);   // 0x00976192
	virtual ~cGZPersistDBRecord();                      // 0x0097598D

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cGZPersistResourceKey GetKey() const;
	virtual int32_t GetAccessFlags() const;
	virtual bool Close();

	virtual void SetKey(cGZPersistResourceKey const &key);
	virtual void SetAccessFlags(int32_t flags);

protected:
	uint16_t refCount;
	uint16_t accessFlags;
	cGZPersistResourceKey key;
	cIGZPersistDBSegment *segment;
};

#endif
