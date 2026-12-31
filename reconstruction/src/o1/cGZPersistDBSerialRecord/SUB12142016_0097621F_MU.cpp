// flags: o1
// stream (primary vtable 0x00AD7CF0 in its subclasses). Multi-byte integers
// are stored little-endian unless the record was opened big-endian; floats
// are never swapped. The record is also a cRZOStream_0097621F (+0x1C) and a cRZIStream_0097621F
// (+0x2C) and shares cGZPersistDBRecord's reference count. Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here.
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBRecord.h"
#include "cGZPersistDBRecord.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZSerializable.h"

// cGZPersistDBSerialRecord_0097621F Get/SetFieldVariant_0097621F (stream type ids differ from cIGZVariant::Type)

class cRZOStream_0097621F : public cIGZOStream
{
public:
	cRZOStream_0097621F(bool useLittleEndian);
	virtual ~cRZOStream_0097621F();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool SetSint8(int8_t value);
	virtual bool SetUint8(uint8_t value);
	virtual bool SetSint16(int16_t value);
	virtual bool SetUint16(uint16_t value);
	virtual bool SetSint32(int32_t value);
	virtual bool SetUint32(uint32_t value);
	virtual bool SetSint64(int64_t value);
	virtual bool SetUint64(uint64_t value);
	virtual bool SetFloat32(float value);
	virtual bool SetFloat64(double value);
	virtual bool SetRZCharStr(const char *str);
	virtual bool SetGZStr(const cIGZString &str);
	virtual bool SetGZSerializable(const cIGZSerializable &data);
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();

	virtual bool Init(bool useLittleEndian);
	virtual bool Shutdown();

protected:
	void EncodeStringLength_0097621F(uint32_t length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

class cRZIStream_0097621F : public cIGZIStream
{
public:
	cRZIStream_0097621F(bool useLittleEndian);
	virtual ~cRZIStream_0097621F();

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
	void DecodeStringLength_0097621F(uint32_t &length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

class cIGZPersistDBSerialRecord_0097621F : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord_0097621F() = 0;

	virtual bool GetFieldUint8_0097621F(uint8_t &value) = 0;
	virtual bool GetFieldUint8_0097621F(uint8_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint8_0097621F(int8_t &value) = 0;
	virtual bool GetFieldSint8_0097621F(int8_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint16_0097621F(uint16_t &value) = 0;
	virtual bool GetFieldUint16_0097621F(uint16_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint16_0097621F(int16_t &value) = 0;
	virtual bool GetFieldSint16_0097621F(int16_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint32_0097621F(uint32_t &value) = 0;
	virtual bool GetFieldUint32_0097621F(uint32_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint32_0097621F(int32_t &value) = 0;
	virtual bool GetFieldSint32_0097621F(int32_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint64_0097621F(uint64_t &value) = 0;
	virtual bool GetFieldUint64_0097621F(uint64_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint64_0097621F(int64_t &value) = 0;
	virtual bool GetFieldSint64_0097621F(int64_t *array, uint32_t length) = 0;
	virtual bool GetFieldFloat32_0097621F(float &value) = 0;
	virtual bool GetFieldFloat32_0097621F(float *array, uint32_t length) = 0;
	virtual bool GetFieldFloat64_0097621F(double &value) = 0;
	virtual bool GetFieldFloat64_0097621F(double *array, uint32_t length) = 0;
	virtual bool GetFieldString_0097621F(cIGZString &string) = 0;
	virtual bool GetFieldResKey_0097621F(cGZPersistResourceKey &key) = 0;
	virtual bool GetFieldVariant(cIGZVariant **outPtr) = 0;
	virtual bool GetFieldVoid_0097621F(void *data, uint32_t length) = 0;

	virtual bool SetFieldUint8_0097621F(uint8_t value) = 0;
	virtual bool SetFieldUint8_0097621F(uint8_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint8_0097621F(int8_t value) = 0;
	virtual bool SetFieldSint8_0097621F(int8_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint16_0097621F(uint16_t value) = 0;
	virtual bool SetFieldUint16_0097621F(uint16_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint16_0097621F(int16_t value) = 0;
	virtual bool SetFieldSint16_0097621F(int16_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint32_0097621F(uint32_t value) = 0;
	virtual bool SetFieldUint32_0097621F(uint32_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint32_0097621F(int32_t value) = 0;
	virtual bool SetFieldSint32_0097621F(int32_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint64_0097621F(uint64_t value) = 0;
	virtual bool SetFieldUint64_0097621F(uint64_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint64_0097621F(int64_t value) = 0;
	virtual bool SetFieldSint64_0097621F(int64_t const *array, uint32_t length) = 0;
	virtual bool SetFieldFloat32_0097621F(float value) = 0;
	virtual bool SetFieldFloat32_0097621F(float const *array, uint32_t length) = 0;
	virtual bool SetFieldFloat64_0097621F(double value) = 0;
	virtual bool SetFieldFloat64_0097621F(double const *array, uint32_t length) = 0;
	virtual bool SetFieldString_0097621F(cIGZString const &string) = 0;
	virtual bool SetFieldResKey_0097621F(cGZPersistResourceKey const &key) = 0;
	virtual bool SetFieldVariant_0097621F(cIGZVariant const *variant) = 0;
	virtual bool SetFieldVoid_0097621F(void const *data, uint32_t length) = 0;

	virtual uint32_t GetSize_0097621F() = 0;
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetPosition_0097621F() = 0;
	virtual bool SeekAbsolute_0097621F(uint32_t position) = 0;
	virtual bool SeekRelative_0097621F(int32_t offset) = 0;
};

class cGZPersistDBSerialRecord_0097621F :
	public cIGZPersistDBSerialRecord_0097621F,
	public cGZPersistDBRecord,
	public cRZOStream_0097621F,
	public cRZIStream_0097621F
{
public:
	cGZPersistDBSerialRecord_0097621F(cGZPersistResourceKey const &key, cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x00975CB5
	cGZPersistDBSerialRecord_0097621F(cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x009761C4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord_0097621F();
	virtual bool SetRZCharStr(const char *str);   // 0x00976A6E (cRZOStream_0097621F slot)
	virtual bool SetGZStr(const cIGZString &str);     // 0x00975B6B
	virtual bool SetVoid(const void *buffer, uint32_t size);   // 0x00975C10
	virtual bool GetGZStr(cIGZString &out);           // 0x00975B9A
	virtual bool Skip(uint32_t bytes);                // 0x00975C34
	virtual bool GetError() const;                    // 0x0094A5EA
	virtual bool GetVoid(void *buffer, uint32_t size);   // 0x00975C08

	virtual bool GetFieldUint8_0097621F(uint8_t &value);
	virtual bool GetFieldUint8_0097621F(uint8_t *array, uint32_t length);
	virtual bool GetFieldSint8_0097621F(int8_t &value);
	virtual bool GetFieldSint8_0097621F(int8_t *array, uint32_t length);
	virtual bool GetFieldUint16_0097621F(uint16_t &value);
	virtual bool GetFieldUint16_0097621F(uint16_t *array, uint32_t length);
	virtual bool GetFieldSint16_0097621F(int16_t &value);
	virtual bool GetFieldSint16_0097621F(int16_t *array, uint32_t length);
	virtual bool GetFieldUint32_0097621F(uint32_t &value);
	virtual bool GetFieldUint32_0097621F(uint32_t *array, uint32_t length);
	virtual bool GetFieldSint32_0097621F(int32_t &value);
	virtual bool GetFieldSint32_0097621F(int32_t *array, uint32_t length);
	virtual bool GetFieldUint64_0097621F(uint64_t &value);
	virtual bool GetFieldUint64_0097621F(uint64_t *array, uint32_t length);
	virtual bool GetFieldSint64_0097621F(int64_t &value);
	virtual bool GetFieldSint64_0097621F(int64_t *array, uint32_t length);
	virtual bool GetFieldFloat32_0097621F(float &value);
	virtual bool GetFieldFloat32_0097621F(float *array, uint32_t length);
	virtual bool GetFieldFloat64_0097621F(double &value);
	virtual bool GetFieldFloat64_0097621F(double *array, uint32_t length);
	virtual bool GetFieldString_0097621F(cIGZString &string);
	virtual bool GetFieldResKey_0097621F(cGZPersistResourceKey &key);
	virtual bool GetFieldVariant(cIGZVariant **outPtr);
	virtual bool GetFieldVoid_0097621F(void *data, uint32_t length) = 0;

	virtual bool SetFieldUint8_0097621F(uint8_t value);
	virtual bool SetFieldUint8_0097621F(uint8_t const *array, uint32_t length);
	virtual bool SetFieldSint8_0097621F(int8_t value);
	virtual bool SetFieldSint8_0097621F(int8_t const *array, uint32_t length);
	virtual bool SetFieldUint16_0097621F(uint16_t value);
	virtual bool SetFieldUint16_0097621F(uint16_t const *array, uint32_t length);
	virtual bool SetFieldSint16_0097621F(int16_t value);
	virtual bool SetFieldSint16_0097621F(int16_t const *array, uint32_t length);
	virtual bool SetFieldUint32_0097621F(uint32_t value);
	virtual bool SetFieldUint32_0097621F(uint32_t const *array, uint32_t length);
	virtual bool SetFieldSint32_0097621F(int32_t value);
	virtual bool SetFieldSint32_0097621F(int32_t const *array, uint32_t length);
	virtual bool SetFieldUint64_0097621F(uint64_t value);
	virtual bool SetFieldUint64_0097621F(uint64_t const *array, uint32_t length);
	virtual bool SetFieldSint64_0097621F(int64_t value);
	virtual bool SetFieldSint64_0097621F(int64_t const *array, uint32_t length);
	virtual bool SetFieldFloat32_0097621F(float value);
	virtual bool SetFieldFloat32_0097621F(float const *array, uint32_t length);
	virtual bool SetFieldFloat64_0097621F(double value);
	virtual bool SetFieldFloat64_0097621F(double const *array, uint32_t length);
	virtual bool SetFieldString_0097621F(cIGZString const &string);
	virtual bool SetFieldResKey_0097621F(cGZPersistResourceKey const &key);
	virtual bool SetFieldVariant_0097621F(cIGZVariant const *variant);
	virtual bool SetFieldVoid_0097621F(void const *data, uint32_t length) = 0;

protected:
	bool useLittleEndian;   // +0x3C
};

class f110VarStub_0097621F
{
public:
	f110VarStub_0097621F();   // 0x009166D4 (cRZVariant constructor)
	uint32_t data[5];
};

#define SCALAR_CASE_0097621F(id, getter, ctype, setter) \
	case id: \
	{ \
		uint32_t v; \
		ok = getter(*(ctype *)&v); \
		if (ok) \
			variant->setter(v); \
		break; \
	}

#define ARRAY_CASE_0097621F(id, ctype, gtype, getter, setter) \
	case id: \
	{ \
		if (!GetFieldUint32_0097621F(count)) \
		{ \
			ok = false; \
			break; \
		} \
		ctype stackBuf[0x80]; \
		ctype *heap = count > 0x80 ? new ctype[count] : 0; \
		ctype *buf = heap ? heap : stackBuf; \
		ok = getter((gtype *)buf, count); \
		variant->setter(buf, count); \
		delete[] heap; \
		break; \
	}

#pragma code_seg(".text$0097621F")
bool cGZPersistDBSerialRecord_0097621F::GetFieldVariant(cIGZVariant **outPtr)
{
	uint32_t count = 0;
	uint32_t type;
	if (!GetFieldUint32_0097621F(type))
		return false;
	cIGZVariant *variant = (cIGZVariant *)new f110VarStub_0097621F;
	variant->AddRef();
	bool ok;
	switch (type)
	{
	case 0:
		ok = true;
		break;
	case 11:
	{
		bool b;
		ok = GetFieldUint8_0097621F(*(uint8_t *)&b);
		if (ok)
			variant->SetValBool(b != 0);
		break;
	}
	SCALAR_CASE_0097621F(1, GetFieldUint8_0097621F, uint8_t, SetValUint8)
	SCALAR_CASE_0097621F(5, GetFieldSint8_0097621F, int8_t, SetValSint8)
	SCALAR_CASE_0097621F(2, GetFieldUint16_0097621F, uint16_t, SetValUint16)
	SCALAR_CASE_0097621F(6, GetFieldSint16_0097621F, int16_t, SetValSint16)
	SCALAR_CASE_0097621F(3, GetFieldUint32_0097621F, uint32_t, SetValUint32)
	SCALAR_CASE_0097621F(7, GetFieldSint32_0097621F, int32_t, SetValSint32)
	case 4:
	{
		uint64_t v;
		ok = GetFieldUint64_0097621F(v);
		if (ok)
			variant->SetValUint64(v);
		break;
	}
	case 8:
	{
		int64_t v;
		ok = GetFieldSint64_0097621F(v);
		if (ok)
			variant->SetValSint64(v);
		break;
	}
	case 9:
	{
		float v;
		ok = GetFieldFloat32_0097621F(v);
		if (ok)
			variant->SetValFloat32(v);
		break;
	}
	case 10:
	{
		double v;
		ok = GetFieldFloat64_0097621F(v);
		if (ok)
			variant->SetValFloat64(v);
		break;
	}
	SCALAR_CASE_0097621F(12, GetFieldUint8_0097621F, uint8_t, SetValRZChar)
	case 0x8000:
	{
		if (!GetFieldUint32_0097621F(count))
		{
			ok = false;
			break;
		}
		uint8_t stackBuf[0x80];
		uint8_t *heap = count > 0x80 ? new uint8_t[count] : 0;
		uint8_t *buf = heap ? heap : stackBuf;
		ok = GetFieldVoid_0097621F(buf, count);
		variant->RefVoid(buf, count);
		delete[] heap;
		break;
	}
	ARRAY_CASE_0097621F(0x800B, bool, uint8_t, GetFieldUint8_0097621F, RefBool)
	ARRAY_CASE_0097621F(0x8001, uint8_t, uint8_t, GetFieldUint8_0097621F, RefUint8)
	ARRAY_CASE_0097621F(0x8005, int8_t, int8_t, GetFieldSint8_0097621F, RefSint8)
	ARRAY_CASE_0097621F(0x8002, uint16_t, uint16_t, GetFieldUint16_0097621F, RefUint16)
	ARRAY_CASE_0097621F(0x8006, int16_t, int16_t, GetFieldSint16_0097621F, RefSint16)
	ARRAY_CASE_0097621F(0x8003, uint32_t, uint32_t, GetFieldUint32_0097621F, RefUint32)
	ARRAY_CASE_0097621F(0x8007, int32_t, int32_t, GetFieldSint32_0097621F, RefSint32)
	ARRAY_CASE_0097621F(0x8004, uint64_t, uint64_t, GetFieldUint64_0097621F, RefUint64)
	ARRAY_CASE_0097621F(0x8008, int64_t, int64_t, GetFieldSint64_0097621F, RefSint64)
	ARRAY_CASE_0097621F(0x8009, float, float, GetFieldFloat32_0097621F, RefFloat32)
	ARRAY_CASE_0097621F(0x800A, double, double, GetFieldFloat64_0097621F, RefFloat64)
	ARRAY_CASE_0097621F(0x8011, char, uint8_t, GetFieldUint8_0097621F, RefChar)
	ARRAY_CASE_0097621F(0x8010, uint16_t, uint16_t, GetFieldUint16_0097621F, RefRZUnicodeChar)
	case 0x800C:
	{
		cRZString str;
		ok = GetFieldString_0097621F(str);
		variant->RefRZChar((char *)str.data(), str.size());
		break;
	}
	default:
		variant->Release();
		return false;
	}
	if (ok)
	{
		*outPtr = variant;
		return true;
	}
	variant->Release();
	return false;
}
#pragma code_seg()

// submitted: noratheexplora
