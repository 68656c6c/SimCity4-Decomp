#ifndef SC4_CIGZPERSISTREADER_H
#define SC4_CIGZPERSISTREADER_H

#include "cGZPersistTypeInfo.h"
#include "gzcom.h"

class cIGZIStream;
class cIGZPersistResource2;

class cIGZPersistReader : public cIGZUnknown
{
public:
	virtual void ReadRoot(cIGZPersistResource2 *resource, cIGZIStream *stream) = 0;
	virtual bool ReadBool(char const *name) = 0;
	virtual int8_t ReadSint8(char const *name) = 0;
	virtual uint8_t ReadUint8(char const *name) = 0;
	virtual int16_t ReadSint16(char const *name) = 0;
	virtual uint16_t ReadUint16(char const *name) = 0;
	virtual int32_t ReadSint32(char const *name) = 0;
	virtual uint32_t ReadUint32(char const *name) = 0;
	virtual float ReadFloat32(char const *name) = 0;
	virtual double ReadFloat64(char const *name) = 0;
	virtual void ReadBoolArray(char const *name, bool *array, uint32_t length) = 0;
	virtual void ReadSint8Array(char const *name, int8_t *array, uint32_t length) = 0;
	virtual void ReadUint8Array(char const *name, uint8_t *array, uint32_t length) = 0;
	virtual void ReadSint16Array(char const *name, int16_t *array, uint32_t length) = 0;
	virtual void ReadUint16Array(char const *name, uint16_t *array, uint32_t length) = 0;
	virtual void ReadSint32Array(char const *name, int32_t *array, uint32_t length) = 0;
	virtual void ReadUint32Array(char const *name, uint32_t *array, uint32_t length) = 0;
	virtual void ReadFloat32Array(char const *name, float *array, uint32_t length) = 0;
	virtual void ReadFloat64Array(char const *name, double *array, uint32_t length) = 0;
	virtual void ReadString(char const *name, cIGZString *str) = 0;
	virtual void SkipBytes(char const *name, uint32_t length) = 0;
	virtual void ReadObject(char const *name, uint32_t iid, void **out) = 0;
	virtual void ReadObjectRef(char const *name, uint32_t iid, void **out) = 0;
	virtual cGZPersistTypeInfo ReadTypeInfo() = 0;
	virtual cIGZIStream *InputStream() = 0;
};

#endif
