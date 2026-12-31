#ifndef SC4_CGZPERSISTBINARYREADER_H
#define SC4_CGZPERSISTBINARYREADER_H
// cGZPersistBinaryReader, from src/o1/cGZPersistBinaryReader/GZPersistBinaryReader.cpp
// Its layout follows Scion. The smart pointer as Scion's: the copy constructor adds a reference.

#include <vector>
#include "gzcom.h"
#include "cGZPersistTypeInfo.h"
#include "cIGZIStream.h"
#include "cIGZPersistReader.h"
#include "cIGZPersistResource2.h"
#include "cIGZString.h"

class cGZPersistBinaryReader : public cIGZPersistReader
{
public:
	virtual ~cGZPersistBinaryReader();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void ReadRoot(cIGZPersistResource2 *resource, cIGZIStream *stream);
	virtual bool ReadBool(char const *name);
	virtual int8_t ReadSint8(char const *name);
	virtual uint8_t ReadUint8(char const *name);
	virtual int16_t ReadSint16(char const *name);
	virtual uint16_t ReadUint16(char const *name);
	virtual int32_t ReadSint32(char const *name);
	virtual uint32_t ReadUint32(char const *name);
	virtual float ReadFloat32(char const *name);
	virtual double ReadFloat64(char const *name);
	virtual void ReadBoolArray(char const *name, bool *array, uint32_t length);
	virtual void ReadSint8Array(char const *name, int8_t *array, uint32_t length);
	virtual void ReadUint8Array(char const *name, uint8_t *array, uint32_t length);
	virtual void ReadSint16Array(char const *name, int16_t *array, uint32_t length);
	virtual void ReadUint16Array(char const *name, uint16_t *array, uint32_t length);
	virtual void ReadSint32Array(char const *name, int32_t *array, uint32_t length);
	virtual void ReadUint32Array(char const *name, uint32_t *array, uint32_t length);
	virtual void ReadFloat32Array(char const *name, float *array, uint32_t length);
	virtual void ReadFloat64Array(char const *name, double *array, uint32_t length);
	virtual void ReadString(char const *name, cIGZString *str);
	virtual void SkipBytes(char const *name, uint32_t length);
	virtual void ReadObject(char const *name, uint32_t iid, void **out);
	virtual void ReadObjectRef(char const *name, uint32_t iid, void **out);
	virtual cGZPersistTypeInfo ReadTypeInfo();
	virtual cIGZIStream *InputStream();

protected:
	struct cResourceInfo
	{
		std::vector<cIGZUnknown *> objects;
		std::vector<cIGZUnknown *> references;
		cIGZIStream *stream;
		cIGZUnknown *resource;
	};

	int32_t refCount;                      // +0x04
	std::deque<cResourceInfo> resources;   // +0x08
};

#endif
