#ifndef SC4_CIGZPROPERTYIO_H
#define SC4_CIGZPROPERTYIO_H

#include "gzcom.h"

struct cGZGuid;
struct cGZPersistResourceKey;
class cIGZString;

class __declspec(novtable) cIGZPropertyIO
{
public:
	virtual ~cIGZPropertyIO() {}
	virtual bool ReadGuid(cGZGuid *value) = 0;
	virtual bool ReadKey(cGZPersistResourceKey *value) = 0;
	virtual bool ReadString(cIGZString *value) = 0;
	virtual bool ReadFloat64(double *value) = 0;
	virtual bool ReadFloat32(float *value) = 0;
	virtual bool ReadSint64(int64_t *value) = 0;
	virtual bool ReadUint64(uint64_t *value) = 0;
	virtual bool ReadSint32(int32_t *value) = 0;
	virtual bool ReadUint32(uint32_t *value) = 0;
	virtual bool ReadSint16(int16_t *value) = 0;
	virtual bool ReadUint16(uint16_t *value) = 0;
	virtual bool ReadSint8(int8_t *value) = 0;
	virtual bool ReadUint8(uint8_t *value) = 0;
	virtual bool WriteGuid(char const *name, cGZGuid *value) = 0;
	virtual bool WriteKey(cGZPersistResourceKey *value) = 0;
	virtual bool WriteString(cIGZString *value) = 0;
	virtual bool WriteFloat64(double *value) = 0;
	virtual bool WriteFloat32(float *value) = 0;
	virtual bool WriteSint64(int64_t *value) = 0;
	virtual bool WriteUint64(uint64_t *value) = 0;
	virtual bool WriteSint32(int32_t *value) = 0;
	virtual bool WriteUint32(uint32_t *value) = 0;
	virtual bool WriteSint16(int16_t *value) = 0;
	virtual bool WriteUint16(uint16_t *value) = 0;
	virtual bool WriteSint8(int8_t *value) = 0;
	virtual bool WriteUint8(uint8_t *value) = 0;
};

#endif
