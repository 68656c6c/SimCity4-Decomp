#ifndef SC4_CIGZPERSISTSERIALIZABLE2_H
#define SC4_CIGZPERSISTSERIALIZABLE2_H

#include "cGZPersistTypeInfo.h"
#include "gzcom.h"

class cIGZPersistWriter;

class cIGZPersistSerializable2 : public cIGZUnknown
{
public:
	virtual bool ReadFrom(void *reader) = 0;
	virtual cGZPersistTypeInfo TypeInfo() const = 0;
	virtual void WriteTo(cIGZPersistWriter *writer) const = 0;
};

#endif
