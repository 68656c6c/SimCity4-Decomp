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
	virtual bool ReadTokenDef(cGZGuid *value) = 0;
	virtual bool Read(uint8_t *value) = 0;
	virtual bool Read(int8_t *value) = 0;
	virtual bool Read(uint16_t *value) = 0;
	virtual bool Read(int16_t *value) = 0;
	virtual bool Read(uint32_t *value) = 0;
	virtual bool Read(int32_t *value) = 0;
	virtual bool Read(uint64_t *value) = 0;
	virtual bool Read(int64_t *value) = 0;
	virtual bool Read(float *value) = 0;
	virtual bool Read(double *value) = 0;
	virtual bool Read(cIGZString *value) = 0;
	virtual bool Read(cGZPersistResourceKey *value) = 0;
	virtual bool WriteTokenDef(char const *name, cGZGuid *value) = 0;
	virtual bool Write(uint8_t *value) = 0;
	virtual bool Write(int8_t *value) = 0;
	virtual bool Write(uint16_t *value) = 0;
	virtual bool Write(int16_t *value) = 0;
	virtual bool Write(uint32_t *value) = 0;
	virtual bool Write(int32_t *value) = 0;
	virtual bool Write(uint64_t *value) = 0;
	virtual bool Write(int64_t *value) = 0;
	virtual bool Write(float *value) = 0;
	virtual bool Write(double *value) = 0;
	virtual bool Write(cIGZString *value) = 0;
	virtual bool Write(cGZPersistResourceKey *value) = 0;
};

#endif
