#ifndef SC4_CSCPROPERTYHOLDER_H
#define SC4_CSCPROPERTYHOLDER_H

// cSCPropertyHolder (0x14 bytes, vtable 0x00AA6CD8): the properties of an object, sorted by their number. SC4000/SC4Lib/source/SCProperty.cpp
// in the Mac builds, which give the names of the functions and of PropertyData; PropertyLess and the names of the data are ours.
#include <vector>
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cRZAutoRefCount.h"

class cSCPropertyHolder : public cISCPropertyHolder
{
public:
	struct PropertyData
	{
		PropertyData() {}
		PropertyData(const PropertyData &src) : id(src.id), property(src.property) {}
		PropertyData &operator=(const PropertyData &src)
		{
			id = src.id;
			property = src.property;
			return *this;
		}

		uint32_t id;
		cRZAutoRefCount<cISCProperty> property;
	};

	struct PropertyLess
	{
		bool operator()(const PropertyData &a, const PropertyData &b) const { return a.id < b.id; }
	};

	typedef std::vector<PropertyData> tProperties;

	cSCPropertyHolder();                               // 0x005FF100
	cSCPropertyHolder(const cSCPropertyHolder &src);   // 0x005FF120

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005FD200
	virtual uint32_t AddRef();                                   // 0x005F47F0
	virtual uint32_t Release();                                  // 0x005FD370

	virtual bool HasProperty(uint32_t propertyID) const;                                                // 0x005FEB20
	virtual bool GetPropertyList(cIGZUnknownList **list) const;                                         // 0x005FD9F0
	virtual cISCProperty *GetProperty(uint32_t propertyID) const;                                       // 0x005FEB70
	virtual bool GetProperty(uint32_t propertyID, uint32_t &value) const;                               // 0x005FD230
	virtual bool GetProperty(uint32_t propertyID, cIGZString &value) const;                             // 0x005FD260
	virtual bool GetProperty(uint32_t propertyID, uint32_t riid, void **ppvObj) const;                  // 0x005FD2D0
	virtual bool GetProperty(uint32_t propertyID, void *data, uint32_t &size) const;                    // 0x005FD290
	virtual void AddProperty(cISCProperty *property, bool unused);                                      // 0x005FF6D0
	virtual void AddProperty(uint32_t propertyID, const cIGZVariant *value, bool unused);               // 0x005FDEF0
	virtual void AddProperty(uint32_t propertyID, uint32_t value, bool unused);                         // 0x005FF770
	virtual void AddProperty(uint32_t propertyID, const cIGZString &value, bool unused);                // 0x005FF860
	virtual void AddProperty(uint32_t propertyID, cIGZUnknown *value, bool unused);                     // 0x005FF950
	virtual void AddProperty(uint32_t propertyID, void *data, uint32_t size, bool unused);              // 0x005FFA40
	virtual void CopyAddProperty(cISCProperty *property, bool unused);                                  // 0x005FDFD0
	virtual bool RemoveProperty(uint32_t propertyID, bool unused);                                      // 0x005FEBC0
	virtual void RemoveAllProperties(bool unused);                                                      // 0x005FF3C0
	virtual void EnumProperties(FunctionPtr1 callback, void *data) const;                               // 0x005FDA50
	virtual void EnumProperties(FunctionPtr2 filter, FunctionPtr1 callback, void *data) const;          // 0x005FDA80
	virtual void CompactProperties();                                                                   // 0x005FF160

	virtual ~cSCPropertyHolder();                       // 0x005FF150
	virtual bool Write(cIGZOStream &stream) const;      // 0x005FD990
	virtual bool Read(cIGZIStream &stream);             // 0x005FF280

private:
	uint32_t refCount;         // +0x04
	tProperties properties;    // +0x08
};

#endif
