// flags: o1
// stream (primary vtable 0x00AD7CF0 in its subclasses). Multi-byte integers
// are stored little-endian unless the record was opened big-endian; floats
// are never swapped. The record is also a cRZOStream (+0x1C) and a cRZIStream
// (+0x2C) and shares cGZPersistDBRecord's reference count. Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here.
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "sc4_asm.h"
#include "cIGZVariant.h"
#include "cRZString.h"

// cGZPersistDBSerialRecord Get/SetFieldVariant (stream type ids differ from cIGZVariant::Type)

class cIGZIStream;
class cIGZOStream;

class cIGZSerializable : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream &stream) = 0;
	virtual bool Read(cIGZIStream &stream) = 0;
};

class cIGZOStream : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8(int8_t value) = 0;
	virtual bool SetUint8(uint8_t value) = 0;
	virtual bool SetSint16(int16_t value) = 0;
	virtual bool SetUint16(uint16_t value) = 0;
	virtual bool SetSint32(int32_t value) = 0;
	virtual bool SetUint32(uint32_t value) = 0;
	virtual bool SetSint64(int64_t value) = 0;
	virtual bool SetUint64(uint64_t value) = 0;
	virtual bool SetFloat32(float value) = 0;
	virtual bool SetFloat64(double value) = 0;
	virtual bool SetRZCharStr(const char *str) = 0;
	virtual bool SetGZStr(const cIGZString &str) = 0;
	virtual bool SetGZSerializable(const cIGZSerializable &data) = 0;
	virtual bool SetVoid(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() const = 0;
	virtual void SetUserData(cIGZVariant *data) = 0;
	virtual cIGZVariant *GetUserData() = 0;
};

class cIGZIStream : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t bytes) = 0;
	virtual bool GetSint8(int8_t &out) = 0;
	virtual bool GetUint8(uint8_t &out) = 0;
	virtual bool GetSint16(int16_t &out) = 0;
	virtual bool GetUint16(uint16_t &out) = 0;
	virtual bool GetSint32(int32_t &out) = 0;
	virtual bool GetUint32(uint32_t &out) = 0;
	virtual bool GetSint64(int64_t &out) = 0;
	virtual bool GetUint64(uint64_t &out) = 0;
	virtual bool GetFloat32(float &out) = 0;
	virtual bool GetFloat64(double &out) = 0;
	virtual bool GetRZCharStr(char *buffer, uint32_t size) = 0;
	virtual bool GetGZStr(cIGZString &out) = 0;
	virtual bool GetGZSerializable(cIGZSerializable &out) = 0;
	virtual bool GetVoid(void *buffer, uint32_t size) = 0;
	virtual bool GetError() const = 0;
	virtual void SetUserData(cIGZVariant *data) = 0;
	virtual cIGZVariant *GetUserData() = 0;
};

class cRZOStream : public cIGZOStream
{
public:
	cRZOStream(bool useLittleEndian);
	virtual ~cRZOStream();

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
	void EncodeStringLength(uint32_t length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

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

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	cGZPersistResourceKey() {}
	cGZPersistResourceKey(const cGZPersistResourceKey &k) : type(k.type), group(k.group), instance(k.instance) {}
};

class cIGZPersistDBSegment : public cIGZUnknown {};

class cIGZPersistDBRecord : public cIGZUnknown
{
public:
	virtual cGZPersistResourceKey GetKey() = 0;
	virtual int32_t GetAccessFlags() = 0;
	virtual bool Close() = 0;
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;
	virtual bool SetFieldVoid(void const *data, uint32_t length) = 0;
	virtual uint32_t GetSize() = 0;
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetPosition() = 0;
	virtual bool SeekAbsolute(uint32_t position) = 0;
	virtual bool SeekRelative(int32_t offset) = 0;
};

class cGZPersistDBRecord : public cIGZPersistDBRecord
{
public:
	cGZPersistDBRecord(cGZPersistResourceKey const &key, cIGZPersistDBSegment *segment);   // 0x00975C77
	cGZPersistDBRecord(cIGZPersistDBSegment *segment);   // 0x00976192
	virtual ~cGZPersistDBRecord();                      // 0x0097598D

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cGZPersistResourceKey GetKey();
	virtual int32_t GetAccessFlags();
	virtual bool Close();

	virtual void SetKey(cGZPersistResourceKey const &key);
	virtual void SetAccessFlags(int32_t flags);

protected:
	uint16_t refCount;
	uint16_t accessFlags;
	cGZPersistResourceKey key;
	cIGZPersistDBSegment *segment;
};

class cIGZPersistDBSerialRecord : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord() = 0;

	virtual bool GetFieldUint8(uint8_t &value) = 0;
	virtual bool GetFieldUint8(uint8_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint8(int8_t &value) = 0;
	virtual bool GetFieldSint8(int8_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint16(uint16_t &value) = 0;
	virtual bool GetFieldUint16(uint16_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint16(int16_t &value) = 0;
	virtual bool GetFieldSint16(int16_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint32(uint32_t &value) = 0;
	virtual bool GetFieldUint32(uint32_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint32(int32_t &value) = 0;
	virtual bool GetFieldSint32(int32_t *array, uint32_t length) = 0;
	virtual bool GetFieldUint64(uint64_t &value) = 0;
	virtual bool GetFieldUint64(uint64_t *array, uint32_t length) = 0;
	virtual bool GetFieldSint64(int64_t &value) = 0;
	virtual bool GetFieldSint64(int64_t *array, uint32_t length) = 0;
	virtual bool GetFieldFloat32(float &value) = 0;
	virtual bool GetFieldFloat32(float *array, uint32_t length) = 0;
	virtual bool GetFieldFloat64(double &value) = 0;
	virtual bool GetFieldFloat64(double *array, uint32_t length) = 0;
	virtual bool GetFieldString(cIGZString &string) = 0;
	virtual bool GetFieldResKey(cGZPersistResourceKey &key) = 0;
	virtual bool GetFieldVariant(cIGZVariant **outPtr) = 0;
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;

	virtual bool SetFieldUint8(uint8_t value) = 0;
	virtual bool SetFieldUint8(uint8_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint8(int8_t value) = 0;
	virtual bool SetFieldSint8(int8_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint16(uint16_t value) = 0;
	virtual bool SetFieldUint16(uint16_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint16(int16_t value) = 0;
	virtual bool SetFieldSint16(int16_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint32(uint32_t value) = 0;
	virtual bool SetFieldUint32(uint32_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint32(int32_t value) = 0;
	virtual bool SetFieldSint32(int32_t const *array, uint32_t length) = 0;
	virtual bool SetFieldUint64(uint64_t value) = 0;
	virtual bool SetFieldUint64(uint64_t const *array, uint32_t length) = 0;
	virtual bool SetFieldSint64(int64_t value) = 0;
	virtual bool SetFieldSint64(int64_t const *array, uint32_t length) = 0;
	virtual bool SetFieldFloat32(float value) = 0;
	virtual bool SetFieldFloat32(float const *array, uint32_t length) = 0;
	virtual bool SetFieldFloat64(double value) = 0;
	virtual bool SetFieldFloat64(double const *array, uint32_t length) = 0;
	virtual bool SetFieldString(cIGZString const &string) = 0;
	virtual bool SetFieldResKey(cGZPersistResourceKey const &key) = 0;
	virtual bool SetFieldVariant(cIGZVariant const *variant) = 0;
	virtual bool SetFieldVoid(void const *data, uint32_t length) = 0;

	virtual uint32_t GetSize() = 0;
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetPosition() = 0;
	virtual bool SeekAbsolute(uint32_t position) = 0;
	virtual bool SeekRelative(int32_t offset) = 0;
};

class cGZPersistDBSerialRecord :
	public cIGZPersistDBSerialRecord,
	public cGZPersistDBRecord,
	public cRZOStream,
	public cRZIStream
{
public:
	cGZPersistDBSerialRecord(cGZPersistResourceKey const &key, cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x00975CB5
	cGZPersistDBSerialRecord(cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x009761C4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord();
	virtual bool SetRZCharStr(const char *str);   // 0x00976A6E (cRZOStream slot)
	virtual bool SetGZStr(const cIGZString &str);     // 0x00975B6B
	virtual bool SetVoid(const void *buffer, uint32_t size);   // 0x00975C10
	virtual bool GetGZStr(cIGZString &out);           // 0x00975B9A
	virtual bool Skip(uint32_t bytes);                // 0x00975C34
	virtual bool GetError() const;                    // 0x0094A5EA
	virtual bool GetVoid(void *buffer, uint32_t size);   // 0x00975C08

	virtual bool GetFieldUint8(uint8_t &value);
	virtual bool GetFieldUint8(uint8_t *array, uint32_t length);
	virtual bool GetFieldSint8(int8_t &value);
	virtual bool GetFieldSint8(int8_t *array, uint32_t length);
	virtual bool GetFieldUint16(uint16_t &value);
	virtual bool GetFieldUint16(uint16_t *array, uint32_t length);
	virtual bool GetFieldSint16(int16_t &value);
	virtual bool GetFieldSint16(int16_t *array, uint32_t length);
	virtual bool GetFieldUint32(uint32_t &value);
	virtual bool GetFieldUint32(uint32_t *array, uint32_t length);
	virtual bool GetFieldSint32(int32_t &value);
	virtual bool GetFieldSint32(int32_t *array, uint32_t length);
	virtual bool GetFieldUint64(uint64_t &value);
	virtual bool GetFieldUint64(uint64_t *array, uint32_t length);
	virtual bool GetFieldSint64(int64_t &value);
	virtual bool GetFieldSint64(int64_t *array, uint32_t length);
	virtual bool GetFieldFloat32(float &value);
	virtual bool GetFieldFloat32(float *array, uint32_t length);
	virtual bool GetFieldFloat64(double &value);
	virtual bool GetFieldFloat64(double *array, uint32_t length);
	virtual bool GetFieldString(cIGZString &string);
	virtual bool GetFieldResKey(cGZPersistResourceKey &key);
	virtual bool GetFieldVariant(cIGZVariant **outPtr);
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;

	virtual bool SetFieldUint8(uint8_t value);
	virtual bool SetFieldUint8(uint8_t const *array, uint32_t length);
	virtual bool SetFieldSint8(int8_t value);
	virtual bool SetFieldSint8(int8_t const *array, uint32_t length);
	virtual bool SetFieldUint16(uint16_t value);
	virtual bool SetFieldUint16(uint16_t const *array, uint32_t length);
	virtual bool SetFieldSint16(int16_t value);
	virtual bool SetFieldSint16(int16_t const *array, uint32_t length);
	virtual bool SetFieldUint32(uint32_t value);
	virtual bool SetFieldUint32(uint32_t const *array, uint32_t length);
	virtual bool SetFieldSint32(int32_t value);
	virtual bool SetFieldSint32(int32_t const *array, uint32_t length);
	virtual bool SetFieldUint64(uint64_t value);
	virtual bool SetFieldUint64(uint64_t const *array, uint32_t length);
	virtual bool SetFieldSint64(int64_t value);
	virtual bool SetFieldSint64(int64_t const *array, uint32_t length);
	virtual bool SetFieldFloat32(float value);
	virtual bool SetFieldFloat32(float const *array, uint32_t length);
	virtual bool SetFieldFloat64(double value);
	virtual bool SetFieldFloat64(double const *array, uint32_t length);
	virtual bool SetFieldString(cIGZString const &string);
	virtual bool SetFieldResKey(cGZPersistResourceKey const &key);
	virtual bool SetFieldVariant(cIGZVariant const *variant);
	virtual bool SetFieldVoid(void const *data, uint32_t length) = 0;

protected:
	bool useLittleEndian;   // +0x3C
};

uint32_t h13MapCode(uint32_t code);   // 0x0097567E

#define SET_SCALAR(id, getter, setter) \
	case id: \
		ok = setter(variant->getter()); \
		break;

#define SET_ARRAY(id, getter, setter) \
	case id: \
	{ \
		uint32_t count = variant->GetCount(); \
		ok = SetFieldUint32(count); \
		if (ok) \
			ok = setter(variant->getter(), count); \
		break; \
	}

#pragma code_seg(".text$00976AB2")
bool cGZPersistDBSerialRecord::SetFieldVariant(cIGZVariant const *variant)
{
	bool ok = false;
	uint32_t id = h13MapCode(variant->GetType());
	if (SetFieldUint32(id))
	{
	switch (id)
	{
		case 0:
			ok = true;
			break;
		case 11:
			ok = SetFieldUint8(variant->AsBool());
			break;
		SET_SCALAR(1, AsUint8, SetFieldUint8)
		SET_SCALAR(5, AsSint8, SetFieldSint8)
		SET_SCALAR(2, AsUint16, SetFieldUint16)
		SET_SCALAR(6, AsSint16, SetFieldSint16)
		SET_SCALAR(3, AsUint32, SetFieldUint32)
		SET_SCALAR(7, AsSint32, SetFieldSint32)
		SET_SCALAR(4, AsUint64, SetFieldUint64)
		SET_SCALAR(8, AsSint64, SetFieldSint64)
		SET_SCALAR(9, AsFloat32, SetFieldFloat32)
		SET_SCALAR(10, AsFloat64, SetFieldFloat64)
		SET_SCALAR(0x10, AsRZUnicodeChar, SetFieldUint16)
		case 12:
		case 0x11:
			ok = SetFieldUint8(variant->AsRZChar());
			break;
		case 0x800B:
		{
			uint32_t count = variant->GetCount();
			ok = SetFieldUint32(count);
			if (ok)
				ok = SetFieldVoid(variant->RefBool(), count);
			break;
		}
		SET_ARRAY(0x8001, RefUint8, SetFieldUint8)
		SET_ARRAY(0x8005, RefSint8, SetFieldSint8)
		SET_ARRAY(0x8002, RefUint16, SetFieldUint16)
		SET_ARRAY(0x8006, RefSint16, SetFieldSint16)
		SET_ARRAY(0x8003, RefUint32, SetFieldUint32)
		SET_ARRAY(0x8007, RefSint32, SetFieldSint32)
		SET_ARRAY(0x8004, RefUint64, SetFieldUint64)
		SET_ARRAY(0x8008, RefSint64, SetFieldSint64)
		SET_ARRAY(0x8009, RefFloat32, SetFieldFloat32)
		SET_ARRAY(0x800A, RefFloat64, SetFieldFloat64)
		case 0x8011:
		{
			uint32_t count = variant->GetCount();
			ok = SetFieldUint32(count);
			if (ok)
				ok = SetFieldUint8((const uint8_t *)variant->RefChar(), count);
			break;
		}
		SET_ARRAY(0x8010, RefRZUnicodeChar, SetFieldUint16)
		case 0x800C:
		{
			uint32_t count = variant->GetCount();
			cRZString str(variant->RefRZChar(), count);
			ok = SetFieldString(str);
			break;
		}
		case 0x8000:
			ok = SetFieldUint32(variant->GetCount());
			if (ok)
				ok = SetFieldVoid(variant->RefVoid(), variant->GetCount());
			break;
	}
	}
	return ok;
}
#pragma code_seg()
