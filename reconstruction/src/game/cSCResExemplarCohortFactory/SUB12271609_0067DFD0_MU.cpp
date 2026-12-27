// SerialRead of the exemplar factory (0067F1E0) and of the exemplar cohort factory (0067F7D0), with the two
// file-static helpers that both use (0067DFD0, 0067E140)
#include <string.h>
#include <string>
#include <vector>
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#pragma intrinsic(memcmp)

// codegen-only: novtable on both interfaces (without either one the string constructors store the interface
// vtable first; the two helpers and the two readers then differ, 0.007 / 0.322 / 0.310 / 0.067)
class __declspec(novtable) cIGZUnknownNV { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class __declspec(novtable) cIGZString : public cIGZUnknownNV
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const char *src);   // 0x00408480
	cRZString(const char *src, uint32_t length) : std::string(src, length), refCount(0) {}
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	bool EndsWith(const char *suffix, uint32_t length);   // 0x0090E478
	int SkipPast(char delimiter);                        // 0x0090E5DC
	void MakeLower();
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};


struct cGZPersistResourceKey {
    uint32_t type, group, instance;
    cGZPersistResourceKey() : type(0), group(0), instance(0) {}
    // 00431180, body as in the integrated cObj431.cpp: expanded for the binary format, called for the text format
    bool IsEqual(const cGZPersistResourceKey &other) const { return type == other.type && group == other.group && instance == other.instance; }
};

struct cIGZVariant;
struct cIGZPersistDBSerialRecord_0067DFD0 : cIGZUnknownNV {
    virtual void vfn_0x0c_0067DFD0();
    // cl puts overloads into the vtable in reverse order
    virtual bool GetFieldUint8(uint8_t &value);                        // +0x14
    virtual bool GetFieldUint8(uint8_t *values, uint32_t count);       // +0x10
    virtual void vfn_0x18_0067DFD0(); virtual void vfn_0x1c_0067DFD0(); virtual void vfn_0x20_0067DFD0();
    virtual void vfn_0x24_0067DFD0(); virtual void vfn_0x28_0067DFD0(); virtual void vfn_0x2c_0067DFD0();
    virtual void vfn_0x30_0067DFD0();
    virtual bool GetFieldUint32(uint32_t &value);                      // +0x34
    virtual void vfn_0x38_0067DFD0(); virtual void vfn_0x3c_0067DFD0(); virtual void vfn_0x40_0067DFD0();
    virtual void vfn_0x44_0067DFD0(); virtual void vfn_0x48_0067DFD0(); virtual void vfn_0x4c_0067DFD0();
    virtual void vfn_0x50_0067DFD0(); virtual void vfn_0x54_0067DFD0(); virtual void vfn_0x58_0067DFD0();
    virtual void vfn_0x5c_0067DFD0(); virtual void vfn_0x60_0067DFD0();
    virtual bool GetFieldResKey(cGZPersistResourceKey &key);           // +0x64
    virtual bool GetFieldVariant(void **out);                          // +0x68
};

struct cIGZPersistResource_0067DFD0 : cIGZUnknownNV {
    virtual void vfn_0x0c_0067DFD0(); virtual void vfn_0x10_0067DFD0();
    virtual uint32_t GetType();                                        // +0x14
};

struct cIGZPersistResourceManager_0067DFD0 : cIGZUnknownNV {
    virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **out, uint32_t a, void *b);   // +0x0c
};
extern cIGZPersistResourceManager_0067DFD0 *gPersistResourceManager_0067DFD0;   // 00B43CA8

struct cIGZVariant : cIGZUnknownNV {};
struct cRZVariant : cIGZVariant {                                      // 0x14 bytes
    cRZVariant();                                                      // 009166D4
    static void *operator new(size_t size);                            // 005E55E0
    virtual bool QueryInterface(uint32_t iid, void **out); virtual uint32_t AddRef(); virtual uint32_t Release();
    char pad_0x4[0x10];
};

struct cISCProperty_0067DFD0 : cIGZUnknownNV {
    virtual void vfn_0x0c_0067DFD0();
    virtual void SetPropertyID(uint32_t id);                           // +0x10
    virtual void vfn_0x14_0067DFD0(); virtual void vfn_0x18_0067DFD0();
    virtual bool SetPropertyValue(const cIGZVariant &value);           // +0x1c
};
struct cISCResProperty_0067DFD0 : cIGZUnknownNV {
    virtual void vfn_0x0c_0067DFD0();
    virtual void SetPropertyID(uint32_t id);                           // +0x10
    virtual void vfn_0x14_0067DFD0(); virtual void vfn_0x18_0067DFD0();
    virtual bool SetResource(cIGZPersistResource_0067DFD0 *resource);           // +0x1c, takes the key from the resource
    virtual bool SetResourceKey(const cGZPersistResourceKey &key);     // +0x20
};
// property_0067DFD0 whose value lives in a resource of its own (0x38 bytes)
struct cSCResProperty_0067DFD0 : cISCResProperty_0067DFD0, cISCProperty_0067DFD0 {
    using cISCResProperty_0067DFD0::SetPropertyID;
    cSCResProperty_0067DFD0();                                               // 005FDE80
    static void *operator new(size_t size);                            // 005FD8F0
    virtual bool QueryInterface(uint32_t iid, void **out); virtual uint32_t AddRef(); virtual uint32_t Release();
    char pad_0x8[0x30];
};
// property_0067DFD0 with a value of its own (0x1c bytes)
struct cSCProperty_0067DFD0 : cISCProperty_0067DFD0 {
    cSCProperty_0067DFD0(uint32_t id);                                     // 005FDE50
    static void *operator new(size_t size);                            // 005FD840
    virtual bool QueryInterface(uint32_t iid, void **out); virtual uint32_t AddRef(); virtual uint32_t Release();
    char pad_0x4[0x18];
};

struct cISCPropertyHolder_0067DFD0 {
    virtual void vfn_0x00_0067DFD0(); virtual void vfn_0x04_0067DFD0(); virtual void vfn_0x08_0067DFD0(); virtual void vfn_0x0c_0067DFD0();
    virtual void vfn_0x10_0067DFD0(); virtual void vfn_0x14_0067DFD0(); virtual void vfn_0x18_0067DFD0(); virtual void vfn_0x1c_0067DFD0();
    virtual void vfn_0x20_0067DFD0(); virtual void vfn_0x24_0067DFD0(); virtual void vfn_0x28_0067DFD0(); virtual void vfn_0x2c_0067DFD0();
    virtual void vfn_0x30_0067DFD0(); virtual void vfn_0x34_0067DFD0(); virtual void vfn_0x38_0067DFD0();
    virtual void AddProperty(const cISCProperty_0067DFD0 &prop, bool notify);   // +0x3c
    virtual void vfn_0x40_0067DFD0(); virtual void vfn_0x44_0067DFD0();
    virtual void RemoveAllProperties(bool notify);                     // +0x48
};

struct PropertyData_0067DFD0 {
    uint32_t id;
    cRZAutoRefCount<cISCProperty_0067DFD0> property_0067DFD0;
};

// whole text of a text record, with the current read position
struct cExemplarReader_0067DFD0 {
    std::vector<char> text;
    const char *cur, *end;
    cExemplarReader_0067DFD0(cIGZPersistDBSerialRecord_0067DFD0 &record);                    // 0067CAC0
    bool GetDataEntry(cRZString &name, cRZString &value);                 // 0067E0B0
};
uint32_t RZConvertToUint32A_0067DFD0(const char *text);                                                        // 0090FE93
extern "C" int __cdecl FUN_00a04487_0067DFD0(const char *a, const char *b);                             // case-insensitive compare
bool ReadCountLine_0067DFD0(cExemplarReader_0067DFD0 &reader_0067DFD0, const cRZString &name, uint32_t &count);               // 0067E250
bool ReadPropertyLine_0067DFD0(cExemplarReader_0067DFD0 &reader_0067DFD0, uint32_t &id, cRZVariant &value);                   // 0067F0D0

struct cISCResExemplarCohort_0067DFD0 : cIGZUnknownNV {
    virtual void vfn_0x0c_0067DFD0();
    virtual void vfn_0x10_0067DFD0(); virtual void vfn_0x14_0067DFD0(); virtual void vfn_0x18_0067DFD0();
    virtual void SetParent(cISCResExemplarCohort_0067DFD0 *parent, bool notify); // +0x1c
    virtual void vfn_0x20_0067DFD0(); virtual void vfn_0x24_0067DFD0(); virtual void vfn_0x28_0067DFD0(); virtual void vfn_0x2c_0067DFD0();
    virtual void vfn_0x30_0067DFD0();
    virtual void CompactProperties();                                  // +0x34
};
struct cSCResExemplarCohort_0067DFD0 : cISCResExemplarCohort_0067DFD0, cIGZPersistResource_0067DFD0 {
    virtual void DebugInstanceTag_0067DFD0(cIGZString &tag);                    // +0x38
    virtual void GenerateCachedMap(std::vector<PropertyData_0067DFD0> *map);    // +0x3c, 0: the map of the object itself
    char pad_0x8[0x14];
    cISCPropertyHolder_0067DFD0 properties;                                     // +0x1c
    int pad_0x20;
    std::vector<PropertyData_0067DFD0> entries;                                 // +0x24
};

extern const char kCohortBinarySignature_0067DFD0[];   // 00AAF37C "CQZB1###"
extern const char kCohortTextSignature_0067DFD0[];     // 00AAF370 "CQZT1###\r\n"

struct cISCResExemplar_0067DFD0 {
    virtual void vfn_0x00_0067DFD0(); virtual void vfn_0x04_0067DFD0(); virtual void vfn_0x08_0067DFD0(); virtual void vfn_0x0c_0067DFD0();
    virtual void vfn_0x10_0067DFD0(); virtual void vfn_0x14_0067DFD0(); virtual void vfn_0x18_0067DFD0(); virtual void vfn_0x1c_0067DFD0();
    virtual void vfn_0x20_0067DFD0(); virtual void vfn_0x24_0067DFD0();
    virtual void SetCohort(cISCResExemplarCohort_0067DFD0 *cohort, bool notify); // +0x28
    virtual void vfn_0x2c_0067DFD0(); virtual void vfn_0x30_0067DFD0();
    virtual void CompactProperties();                                  // +0x34
};
struct cSCResExemplar_0067DFD0 : cISCResExemplar_0067DFD0, cIGZPersistResource_0067DFD0 {
    virtual void DebugInstanceTag_0067DFD0(cIGZString &tag);                    // +0x38
    virtual void GenerateCachedMap(std::vector<PropertyData_0067DFD0> *map);    // +0x3c, 0: the map of the object itself
    char pad_0x8[0x14];
    cISCPropertyHolder_0067DFD0 properties;                                     // +0x1c
    int pad_0x20;
    std::vector<PropertyData_0067DFD0> entries;                                 // +0x24
};
struct cSCResExemplarFactory_0067DFD0 {
    void *vt;
    char pad_0x4[0x10];
    typedef std::hash_map<uint32_t, uint32_t> tIgnoredMap_0067DFD0;
    tIgnoredMap_0067DFD0 ignored;                                               // +0x14, ids that are skipped on load
    bool SerialRead(cIGZPersistResource_0067DFD0 &resource, cIGZPersistDBSerialRecord_0067DFD0 &record);
};

struct cSCResExemplarCohortFactory_0067DFD0 {
    void *vt;
    char pad_0x4[0x10];
    typedef std::hash_map<uint32_t, uint32_t> tIgnoredMap_0067DFD0;
    tIgnoredMap_0067DFD0 ignored;                                               // +0x14, ids that are skipped on load
    bool SerialRead(cIGZPersistResource_0067DFD0 &resource, cIGZPersistDBSerialRecord_0067DFD0 &record);
};

// file-static helper: "Key:{type,group,instance}"; text arrives in eax, key in esi
#pragma code_seg(".text$0067DFD0")
static bool ParseKey_0067DFD0(cRZString *text, cGZPersistResourceKey &key)
{
    if (text->BeginsWith("Key:{", 5) && text->EndsWith("}", 1)) {
        cRZString rest(*text);
        rest.SkipPast('{');
        key.group = RZConvertToUint32A_0067DFD0(rest.c_str());
        rest.SkipPast(',');
        key.instance = RZConvertToUint32A_0067DFD0(rest.c_str());
        rest.SkipPast(',');
        key.type = RZConvertToUint32A_0067DFD0(rest.c_str());
        return true;
    }
    return false;
}
#pragma code_seg()

// file-static helper: key arrives in esi
#pragma code_seg(".text$0067E140")
static bool ReadKeyLine_0067DFD0(cExemplarReader_0067DFD0 &reader_0067DFD0, const cRZString &name, cGZPersistResourceKey &key)
{
    cRZString lineName;
    cRZString lineValue;
    if (reader_0067DFD0.GetDataEntry(lineName, lineValue) && FUN_00a04487_0067DFD0(lineName.c_str(), name.c_str()) == 0)
        return ParseKey_0067DFD0(&lineValue, key);
    return false;
}
#pragma code_seg()

#pragma code_seg(".text$0067F1E0")
bool cSCResExemplarFactory_0067DFD0::SerialRead(cIGZPersistResource_0067DFD0 &resource, cIGZPersistDBSerialRecord_0067DFD0 &record)
{
    bool ok = false;
    cIGZPersistResourceManager_0067DFD0 *manager = gPersistResourceManager_0067DFD0;
    if (resource.GetType() == 0x6534284a) {
        char binaryTag[8] = { 'E', 'Q', 'Z', 'B', '1', '#', '#', '#' };
        char textTag[10] = { 'E', 'Q', 'Z', 'T', '1', '#', '#', '#', '\r', '\n' };
        char header[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        cSCResExemplar_0067DFD0 &exemplar = static_cast<cSCResExemplar_0067DFD0 &>(resource);
        cGZPersistResourceKey key;
        cISCResExemplarCohort_0067DFD0 *parent;
        uint32_t count;
        record.GetFieldUint8(reinterpret_cast<uint8_t *>(header), 8);
        if (memcmp(binaryTag, header, 4) == 0) {
            ok = record.GetFieldResKey(key);
            parent = 0;
            if (!key.IsEqual(cGZPersistResourceKey()))
                ok = manager->GetResource(key, 0x452160fb, (void **)&parent, 0, 0);
            exemplar.SetCohort(parent, false);
            if (parent) {
                parent->Release();
                parent = 0;
            }
            exemplar.properties.RemoveAllProperties(false);
            if (ok)
                ok = record.GetFieldUint32(count);
            if (ok)
                exemplar.entries.reserve(count);
            while (ok && count != 0) {
                uint32_t id;
                uint8_t kind;
                ok = record.GetFieldUint32(id);
                if (ok)
                    ok = record.GetFieldUint8(kind);
                if (kind == 1) {
                    if (ok)
                        ok = record.GetFieldResKey(key);
                    if (ok && ignored.find(id) == ignored.end()) {
                        cRZAutoRefCount<cSCResProperty_0067DFD0> property_0067DFD0;
                        cRZAutoRefCount<cIGZPersistResource_0067DFD0> value;
                        property_0067DFD0 = new cSCResProperty_0067DFD0;
                        property_0067DFD0->SetPropertyID(id);
                        property_0067DFD0->SetResourceKey(key);
                        ok = manager->GetResource(key, 0x456b8f1d, value.AsPPVoid(), 0, 0);
                        if (ok) {
                            property_0067DFD0->SetResource(value);
                            exemplar.properties.AddProperty(*property_0067DFD0, false);
                        }
                    }
                } else if (kind == 0) {
                    cRZAutoRefCount<cIGZVariant> value;
                    if (ok) {
                        ok = record.GetFieldVariant((void **)&value.p);
                        if (ok && ignored.find(id) == ignored.end()) {
                            cRZAutoRefCount<cSCProperty_0067DFD0> property_0067DFD0(new cSCProperty_0067DFD0(0));
                            property_0067DFD0->SetPropertyID(id);
                            property_0067DFD0->SetPropertyValue(*value);
                            exemplar.properties.AddProperty(*property_0067DFD0, false);
                        }
                    }
                } else {
                    ok = false;
                }
                --count;
            }
        } else if (memcmp(textTag, header, 4) == 0) {
            record.GetFieldUint8(reinterpret_cast<uint8_t *>(header), 2);
            cExemplarReader_0067DFD0 reader_0067DFD0(record);
            ok = ReadKeyLine_0067DFD0(reader_0067DFD0, cRZString("ParentCohort"), key);
            if (ok) {
                parent = 0;
                if (!key.IsEqual(cGZPersistResourceKey())) {
                    ok = manager->GetResource(key, 0x452160fb, (void **)&parent, 0, 0);
                    if (parent) {
                        exemplar.SetCohort(parent, false);
                        parent->Release();
                        parent = 0;
                    }
                }
                if (ok) {
                    exemplar.properties.RemoveAllProperties(false);
                    ok = ReadCountLine_0067DFD0(reader_0067DFD0, cRZString("PropCount"), count);
                    if (ok) {
                        exemplar.entries.reserve(count);
                        cRZAutoRefCount<cRZVariant> value(new cRZVariant);
                        for (uint32_t i = 0; i < count; ++i) {
                            uint32_t id = 0;
                            ok = ReadPropertyLine_0067DFD0(reader_0067DFD0, id, *value);
                            if (!ok || ignored.find(id) != ignored.end())
                                break;
                            cRZAutoRefCount<cSCProperty_0067DFD0> property_0067DFD0(new cSCProperty_0067DFD0(0));
                            property_0067DFD0->SetPropertyID(id);
                            property_0067DFD0->SetPropertyValue(*value);
                            exemplar.properties.AddProperty(*property_0067DFD0, false);
                        }
                    }
                }
            }
        } else {
            ok = false;
        }
        if (ok) {
            exemplar.GenerateCachedMap(0);
            exemplar.CompactProperties();
        }
    }
    return ok;
}
#pragma code_seg()

#pragma code_seg(".text$0067F7D0")
bool cSCResExemplarCohortFactory_0067DFD0::SerialRead(cIGZPersistResource_0067DFD0 &resource, cIGZPersistDBSerialRecord_0067DFD0 &record)
{
    bool ok = false;
    cIGZPersistResourceManager_0067DFD0 *manager = gPersistResourceManager_0067DFD0;
    if (resource.GetType() == 0x05342861) {
        char header[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        cSCResExemplarCohort_0067DFD0 &cohort = static_cast<cSCResExemplarCohort_0067DFD0 &>(resource);
        cGZPersistResourceKey key;
        cISCResExemplarCohort_0067DFD0 *parent;
        uint32_t count;
        record.GetFieldUint8(reinterpret_cast<uint8_t *>(header), 8);
        if (memcmp(kCohortBinarySignature_0067DFD0, header, 4) == 0) {
            ok = record.GetFieldResKey(key);
            parent = 0;
            if (!key.IsEqual(cGZPersistResourceKey()))
                ok = manager->GetResource(key, 0x452160fb, (void **)&parent, 0, 0);
            cohort.SetParent(parent, false);
            if (parent) {
                parent->Release();
                parent = 0;
            }
            cohort.entries.clear();
            if (ok)
                ok = record.GetFieldUint32(count);
            if (ok)
                cohort.entries.reserve(count);
            while (ok && count != 0) {
                uint32_t id;
                uint8_t kind;
                ok = record.GetFieldUint32(id);
                if (ok)
                    ok = record.GetFieldUint8(kind);
                if (kind == 1) {
                    if (ok)
                        ok = record.GetFieldResKey(key);
                    if (ok && ignored.find(id) == ignored.end()) {
                        cRZAutoRefCount<cSCResProperty_0067DFD0> property_0067DFD0;
                        cRZAutoRefCount<cIGZPersistResource_0067DFD0> value;
                        property_0067DFD0 = new cSCResProperty_0067DFD0;
                        property_0067DFD0->SetPropertyID(id);
                        property_0067DFD0->SetResourceKey(key);
                        ok = manager->GetResource(key, 0x456b8f1d, value.AsPPVoid(), 0, 0);
                        if (ok) {
                            property_0067DFD0->SetResource(value);
                            cohort.properties.AddProperty(*property_0067DFD0, false);
                        }
                    }
                } else if (kind == 0) {
                    cRZAutoRefCount<cIGZVariant> value;
                    if (ok) {
                        ok = record.GetFieldVariant((void **)&value.p);
                        if (ok && ignored.find(id) == ignored.end()) {
                            cRZAutoRefCount<cSCProperty_0067DFD0> property_0067DFD0(new cSCProperty_0067DFD0(0));
                            property_0067DFD0->SetPropertyID(id);
                            property_0067DFD0->SetPropertyValue(*value);
                            cohort.properties.AddProperty(*property_0067DFD0, false);
                        }
                    }
                } else {
                    ok = false;
                }
                --count;
            }
        } else if (memcmp(kCohortTextSignature_0067DFD0, header, 4) == 0) {
            record.GetFieldUint8(reinterpret_cast<uint8_t *>(header), 2);
            cExemplarReader_0067DFD0 reader_0067DFD0(record);
            ok = ReadKeyLine_0067DFD0(reader_0067DFD0, cRZString("ParentCohort"), key);
            if (ok) {
                parent = 0;
                if (!key.IsEqual(cGZPersistResourceKey())) {
                    ok = manager->GetResource(key, 0x452160fb, (void **)&parent, 0, 0);
                    if (parent) {
                        cohort.SetParent(parent, false);
                        parent->Release();
                        parent = 0;
                    }
                }
                if (ok) {
                    cohort.entries.clear();
                    ok = ReadCountLine_0067DFD0(reader_0067DFD0, cRZString("PropCount"), count);
                    if (ok) {
                        cohort.entries.reserve(count);
                        cRZAutoRefCount<cRZVariant> value(new cRZVariant);
                        for (uint32_t i = 0; i < count && ok; ++i) {
                            uint32_t id = 0;
                            ok = ReadPropertyLine_0067DFD0(reader_0067DFD0, id, *value);
                            if (ok && ignored.find(id) == ignored.end()) {
                                cRZAutoRefCount<cSCProperty_0067DFD0> property_0067DFD0(new cSCProperty_0067DFD0(0));
                                property_0067DFD0->SetPropertyID(id);
                                property_0067DFD0->SetPropertyValue(*value);
                                cohort.properties.AddProperty(*property_0067DFD0, false);
                            }
                        }
                    }
                }
            }
        } else {
            ok = false;
        }
        if (ok) {
            cohort.GenerateCachedMap(0);
            cohort.CompactProperties();
        }
    }
    return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
