#ifndef SC4_CRZISTREAM_H
#define SC4_CRZISTREAM_H
// cRZIStream, from src/o1/cRZOStream/RZStream.cpp.
#include "gzcom.h"
#include "cIGZIStream.h"
#include "cIGZSerializable.h"
#include "cIGZString.h"
#include "cIGZVariant.h"
#include "cRZAutoRefCount.h"

class cRZIStream : public cIGZIStream
{
public:
	cRZIStream(bool useLittleEndian);
	virtual ~cRZIStream();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool GetSint8(int8_t &out);
	virtual bool GetUint8(uint8_t &out);
	virtual bool GetSint16(int16_t &out);
	virtual bool GetUint16(uint16_t &out);
	virtual bool GetSint32(int32_t &out);
	virtual bool GetUint32(uint32_t &out);
	virtual bool GetSint64(int64_t &out);
	virtual bool GetUint64(uint64_t &out);
	virtual bool GetFloat32(float &out);
	virtual bool GetFloat64(double &out);
	virtual bool GetRZCharStr(char *buffer, uint32_t size);
	virtual bool GetGZStr(cIGZString &out);
	virtual bool GetGZSerializable(cIGZSerializable &out);
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();

	virtual bool Init(bool useLittleEndian);
	virtual bool Shutdown();

protected:
	void DecodeStringLength(uint32_t &length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

#endif
