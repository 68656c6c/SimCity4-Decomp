#ifndef SC4_CGZPROPERTYTEXTIO_H
#define SC4_CGZPROPERTYTEXTIO_H

#include "gzcom.h"

struct cGZGuid;
struct cGZPersistResourceKey;
class cIGZPersistDBSerialRecord;
class cIGZString;
class cRZString;

class cGZPropertyTextIO : public cGZPropertyRecordIO
{
public:
	cGZPropertyTextIO(cIGZPersistDBSerialRecord *record) : cGZPropertyRecordIO(record) {}   // 0x0097EE84

	virtual bool ReadGuid(cGZGuid *value);
	virtual bool ReadKey(cGZPersistResourceKey *value);
	virtual bool ReadString(cIGZString *value);
	virtual bool ReadFloat64(double *value);
	virtual bool ReadFloat32(float *value);
	virtual bool ReadSint64(int64_t *value);
	virtual bool ReadSint32(int32_t *value);
	virtual bool ReadUint32(uint32_t *value);
	virtual bool ReadUint16(uint16_t *value);
	virtual bool ReadUint8(uint8_t *value);
	virtual bool WriteGuid(cIGZString *name, cGZGuid *value);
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

	bool WriteText(cRZString const &text);
	bool ReadByte(char *value);
	bool ReadToken(cRZString *token, char delimiter);
	bool ReadUnsigned(uint32_t *value, char delimiter);
	bool ReadSigned(int32_t *value, char delimiter);
};

#endif
