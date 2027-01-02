#ifndef SC4_CSCPROPERTYHOLDER_H
#define SC4_CSCPROPERTYHOLDER_H

// cSCPropertyHolder (0x14 bytes, vtable 0x00AA6CD8): the properties of an object, sorted by their number. SC4000/SC4Lib/source/SCProperty.cpp
// in the Mac builds, which give the names of the functions and of PropertyData; PropertyLess and the names of the data are ours.
#include <vector>
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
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

protected:
	uint32_t refCount;         // +0x04, cSC4Occupant::AddRef() counts it too (0x005E89B0)

private:
	tProperties properties;    // +0x08
};

// cISCExemplarPropertyHolder (IID 0x0AC2B5F7, 5 slots): the exemplar behind a property holder. The class name is from the Mac build, the names of the two
// functions are ours.
class cISCExemplarPropertyHolder : public cIGZUnknown
{
public:
	virtual void SetResExemplar(cISCResExemplar *exemplar) = 0;   // slot 3
	virtual cISCResExemplar *GetResExemplar() = 0;
};

// cSCExemplarPropertyHolder (0x1c bytes, vtables 0x00AA6D50 and 0x00AA6D3C): looks into an exemplar for what it does not hold itself. SC4000/SC4Lib/source/SCProperty.cpp
// in the Mac builds.
class cSCExemplarPropertyHolder : public cSCPropertyHolder, public cISCExemplarPropertyHolder
{
public:
	cSCExemplarPropertyHolder();   // 0x005FF1C0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005FD310
	virtual uint32_t AddRef();                                   // 0x005F47F0
	virtual uint32_t Release();                                  // 0x005FD370

	virtual bool HasProperty(uint32_t propertyID) const;                                         // 0x005FEC20
	virtual bool GetPropertyList(cIGZUnknownList **list) const;                                  // 0x005FECA0
	virtual cISCProperty *GetProperty(uint32_t propertyID) const;                                // 0x005FEDA0
	virtual bool GetProperty(uint32_t propertyID, uint32_t &value) const;                        // 0x005FD230
	virtual bool GetProperty(uint32_t propertyID, cIGZString &value) const;                      // 0x005FD260
	virtual bool GetProperty(uint32_t propertyID, uint32_t riid, void **ppvObj) const;           // 0x005FD2D0
	virtual bool GetProperty(uint32_t propertyID, void *data, uint32_t &size) const;             // 0x005FD290
	virtual void EnumProperties(FunctionPtr1 callback, void *data) const;                        // 0x005FEE10
	virtual void EnumProperties(FunctionPtr2 filter, FunctionPtr1 callback, void *data) const;   // 0x005FEF00

	virtual ~cSCExemplarPropertyHolder();               // 0x005FF220
	virtual bool Write(cIGZOStream &stream) const;      // 0x005FE070
	virtual bool Read(cIGZIStream &stream);             // 0x005FF420

	virtual void SetResExemplar(cISCResExemplar *exemplar);   // 0x00458E60
	virtual cISCResExemplar *GetResExemplar();                // 0x0060CE80

protected:
	cRZAutoRefCount<cISCResExemplar> exemplar;   // +0x18, 0x0064D910 (cSC4PowerPoleOccupant) sets it itself
};

#endif
