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

	virtual bool ReadTokenDef(cGZGuid *value);
	virtual bool Read(uint8_t *value);
	virtual bool Read(int8_t *value);
	virtual bool Read(uint16_t *value);
	virtual bool Read(int16_t *value);
	virtual bool Read(uint32_t *value);
	virtual bool Read(int32_t *value);
	virtual bool Read(uint64_t *value);
	virtual bool Read(int64_t *value);
	virtual bool Read(float *value);
	virtual bool Read(double *value);
	virtual bool Read(cIGZString *value);
	virtual bool Read(cGZPersistResourceKey *value);
	virtual bool WriteTokenDef(char const *name, cGZGuid *value);
	virtual bool Write(uint8_t *value);
	virtual bool Write(int8_t *value);
	virtual bool Write(uint16_t *value);
	virtual bool Write(int16_t *value);
	virtual bool Write(uint32_t *value);
	virtual bool Write(int32_t *value);
	virtual bool Write(uint64_t *value);
	virtual bool Write(int64_t *value);
	virtual bool Write(float *value);
	virtual bool Write(double *value);
	virtual bool Write(cIGZString *value);
	virtual bool Write(cGZPersistResourceKey *value);

protected:
	cIGZPersistDBSerialRecord *record;   // +0x04
	uint32_t position;                   // +0x08
	uint32_t size;                       // +0x0C
};

#endif
