#ifndef SC4_CGZPERSISTDBSERIALRECORD_H
#define SC4_CGZPERSISTDBSERIALRECORD_H
// cGZPersistDBSerialRecord, from src/o1/cGZDBSDFRecord/DB97f_filerd.cpp
// Layout and method set follow Scion.

#include "gzcom.h"
#include "cGZPersistDBRecord.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZString.h"
#include "cIGZVariant.h"
#include "cRZIStream.h"
#include "cRZOStream.h"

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

#endif
