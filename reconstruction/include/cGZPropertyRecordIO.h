#ifndef SC4_CGZPROPERTYRECORDIO_H
#define SC4_CGZPROPERTYRECORDIO_H

#include "cIGZPropertyIO.h"

struct cGZGuid;
struct cGZPersistResourceKey;
class cIGZPersistDBSerialRecord;
class cIGZString;

class cGZPropertyRecordIO : public cIGZPropertyIO
{
public:
	cGZPropertyRecordIO(cIGZPersistDBSerialRecord *record);   // 0x0097EB78
	virtual ~cGZPropertyRecordIO() {}

	virtual bool ReadGuid(cGZGuid *value);
	virtual bool ReadKey(cGZPersistResourceKey *value);
	virtual bool ReadString(cIGZString *value);
	virtual bool ReadFloat64(double *value);
	virtual bool ReadFloat32(float *value);
	virtual bool ReadSint64(int64_t *value);
	virtual bool ReadUint64(uint64_t *value);
	virtual bool ReadSint32(int32_t *value);
	virtual bool ReadUint32(uint32_t *value);
	virtual bool ReadSint16(int16_t *value);
	virtual bool ReadUint16(uint16_t *value);
	virtual bool ReadSint8(int8_t *value);
	virtual bool ReadUint8(uint8_t *value);
	virtual bool WriteGuid(char const *name, cGZGuid *value);
	virtual bool WriteKey(cGZPersistResourceKey *value);
	virtual bool WriteString(cIGZString *value);
	virtual bool WriteFloat64(double *value);
	virtual bool WriteFloat32(float *value);
	virtual bool WriteSint64(int64_t *value);
	virtual bool WriteUint64(uint64_t *value);
	virtual bool WriteSint32(int32_t *value);
	virtual bool WriteUint32(uint32_t *value);
	virtual bool WriteSint16(int16_t *value);
	virtual bool WriteUint16(uint16_t *value);
	virtual bool WriteSint8(int8_t *value);
	virtual bool WriteUint8(uint8_t *value);

protected:
	cIGZPersistDBSerialRecord *record;   // +0x04
	uint32_t position;                   // +0x08
	uint32_t size;                       // +0x0C
};

#endif
