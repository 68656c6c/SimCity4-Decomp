#ifndef SC4_F104RDIFACE_H
#define SC4_F104RDIFACE_H

#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZString;

// methods shared with the record interfaces carry their names
class f104RdIface
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t GetSize() = 0;
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;
	virtual bool SetFieldVoid(const void *data, uint32_t length) = 0;
	virtual uint32_t V06(uint32_t a, uint32_t b) = 0;
	virtual uint32_t V07(uint32_t a, uint32_t b) = 0;
	virtual bool Tell(uint32_t *out) = 0;
	virtual bool Seek(uint32_t a, uint32_t b) = 0;
	virtual void Flush() = 0;
	virtual bool GetPath(cIGZString **out) = 0;
	virtual bool GetName(cIGZString **out) = 0;
	virtual bool GetExtension(cIGZString **out) = 0;
	virtual bool V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode) = 0;
	virtual bool V15() = 0;
	virtual bool V16() = 0;
};

#endif
