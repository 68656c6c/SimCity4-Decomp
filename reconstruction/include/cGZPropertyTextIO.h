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

	virtual bool ReadTokenDef(cGZGuid *value);
	virtual bool Read(uint8_t *value);
	virtual bool Read(uint16_t *value);
	virtual bool Read(uint32_t *value);
	virtual bool Read(int32_t *value);
	virtual bool Read(int64_t *value);
	virtual bool Read(float *value);
	virtual bool Read(double *value);
	virtual bool Read(cIGZString *value);
	virtual bool Read(cGZPersistResourceKey *value);
	virtual bool WriteTokenDef(cIGZString *name, cGZGuid *value);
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

	bool WriteText(cRZString const &text);
	bool ReadByte(char *value);
	bool ReadToken(cRZString *token, char delimiter);
	bool ReadUnsigned(uint32_t *value, char delimiter);
	bool ReadSigned(int32_t *value, char delimiter);
};

#endif
