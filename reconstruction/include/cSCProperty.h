#ifndef SC4_CSCPROPERTY_H
#define SC4_CSCPROPERTY_H

// cSCProperty (0x1c bytes): a property that is its own value. Vtables 0x00AA6988 and 0x00AA6788; the name and the two bases are in the Mac build.
#include "RZNodePoolAlloc.h"
#include "cISCProperty.h"
#include "cRZVariant.h"

extern cNodePool DAT_00b0a9e8;   // the pool of the properties

class cSCProperty : public cISCProperty, public cRZVariant
{
public:
	cSCProperty(uint32_t propertyID) : propertyID(propertyID) {}

	static void *operator new(size_t) { return TakePoolBlock(DAT_00b0a9e8); }

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetPropertyID() const;
	virtual void SetPropertyID(uint32_t value);
	virtual cIGZVariant *GetPropertyValue();
	virtual const cIGZVariant *GetPropertyValue() const;
	virtual bool SetPropertyValue(const cIGZVariant &value);
	virtual bool Write(cIGZOStream &stream) const;   // 0x005FD870
	virtual bool Read(cIGZIStream &stream);          // 0x005FD8B0

private:
	uint32_t propertyID;   // +0x18
};

// The value for writing. The program takes it from slot 5, where cISCProperty.h has the const overload: the two overloads are probably the
// other way round (their bodies are one function, 0x005FD7E0). Our name; not needed once the header has that order.
inline cIGZVariant *GetValueToSet(const cISCProperty *property)
{
	return const_cast<cIGZVariant *>(property->GetPropertyValue());
}

#endif
