// flags: o1
// cPropertySetUint32XmlReader::HandleEndElement (0x009425A2): at the end of a property element, reads its
// Name and Value attributes from the attribute map and stores the typed property in the sink.
#include <new>
#include <string>
#include <map>
#include "gzcom.h"
#include "cIGZString.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src);   // 0x00408480
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src);   // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();
	const char *CStr();   // 0x009D7E63 (ToChar's code, called directly)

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

inline bool operator<(const cRZString &a, const cRZString &b) { return static_cast<const std::string &>(a) < static_cast<const std::string &>(b); }
class cSndValue_009425A2
{
public:
	virtual ~cSndValue_009425A2() {}
	virtual bool CopyFrom(const cSndValue_009425A2 *other) = 0;
	virtual bool Assign(const cSndValue_009425A2 &other) = 0;
	virtual cSndValue_009425A2 *CloneInto(void *buffer) const = 0;
	virtual uint32_t GetType() const = 0;
	virtual uint32_t GetSize() const = 0;
	virtual uint32_t GetDataSize() const = 0;
	virtual int Compare(const cSndValue_009425A2 &other) const = 0;
	virtual int Compare2(const cSndValue_009425A2 &other) const = 0;
};

template <class T, uint32_t kType> class tSndValue_009425A2 : public cSndValue_009425A2
{
public:
	tSndValue_009425A2() : value(0) {}
	tSndValue_009425A2(T v) : value(v) {}
	virtual bool CopyFrom(const cSndValue_009425A2 *other)
	{
		if (other && other->GetType() == GetType())
		{
			value = static_cast<const tSndValue_009425A2 *>(other)->value;
			return true;
		}
		return false;
	}
	virtual bool Assign(const cSndValue_009425A2 &other)
	{
		if (other.GetType() == GetType())
		{
			value = static_cast<const tSndValue_009425A2 &>(other).value;
			return true;
		}
		return false;
	}
	virtual cSndValue_009425A2 *CloneInto(void *buffer) const
	{
		if (buffer)
			new (buffer) tSndValue_009425A2(*this);
		return (cSndValue_009425A2 *)buffer;
	}
	virtual uint32_t GetType() const { return kType; }
	virtual uint32_t GetSize() const { return sizeof(*this); }
	virtual uint32_t GetDataSize() const { return GetSize() - 4; }
	virtual int Compare(const cSndValue_009425A2 &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_009425A2 &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}
	virtual int Compare2(const cSndValue_009425A2 &other) const
	{
		const char *p = (const char *)&value;
		const char *end = p + 4;
		const char *q = (const char *)&static_cast<const tSndValue_009425A2 &>(other).value;
		for (; p < end; p++, q++)
		{
			if (*p < *q)
				return -1;
			if (*p > *q)
				return 1;
		}
		return 0;
	}
	T value;
};

class cSndStringValue_009425A2 : public cSndValue_009425A2
{
public:
	cSndStringValue_009425A2(const cIGZString &text);   // 0x009407F4
	virtual ~cSndStringValue_009425A2();                // 0x0094002A
	virtual bool CopyFrom(const cSndValue_009425A2 *other);
	virtual bool Assign(const cSndValue_009425A2 &other);
	virtual cSndValue_009425A2 *CloneInto(void *buffer) const;
	virtual uint32_t GetType() const;
	virtual uint32_t GetSize() const;
	virtual uint32_t GetDataSize() const;
	virtual int Compare(const cSndValue_009425A2 &other) const;
	virtual int Compare2(const cSndValue_009425A2 &other) const;
private:
	cIGZString *value;
};

class cIPropSink_009425A2 : public cIGZUnknown
{
public:
	virtual bool SetValue(const uint32_t *id, const cSndValue_009425A2 &value) = 0;
};


class cVarStr_009425A2   // 0x14-byte variant parsed from a string
{
public:
	cVarStr_009425A2(const cIGZString *s);   // 0x00915CDE
	~cVarStr_009425A2();                     // 0x00915EB5
	float AsFloat();                // 0x0091567A
private:
	char d[0x14];
};

extern "C" int __cdecl strcmp(const char *a, const char *b);
extern "C" int __cdecl isdigit(int c);
unsigned long RZStringToULong_009425A2(const char *s);            // 0x0090FE93
uint32_t StringHashKey_009425A2(const char *s, bool caseSensitive);   // 0x00932F76

class cPropertySetUint32XmlReader_009425A2
{
public:
	virtual bool HandleEndElement(const char *element);
	char pad_0x4[8];
	cIPropSink_009425A2 *sink;       // +0xC
	std::map<cRZString, cRZString> attrs;   // +0x10
	cRZString defValue;     // +0x1C
};

typedef tSndValue_009425A2<uint32_t, 0xEB61E4F7> cSndUint32Value_009425A2;
typedef tSndValue_009425A2<float, 0xABC78708> cSndFloatValue_009425A2;

__forceinline bool IsNumber_009425A2(cRZString &v)
{
	const char *s = v.CStr();
	if (v.cRZString::Strlen() == 0 || !isdigit(*s))
		return false;
	return true;
}
#pragma code_seg(".text$009425A2")
bool cPropertySetUint32XmlReader_009425A2::HandleEndElement(const char *element)
{
	cRZString value(defValue);
	cRZString name;
	for (std::map<cRZString, cRZString>::iterator it = attrs.begin(); it != attrs.end(); ++it)
	{
		const cRZString &key = it->first;
		const cRZString &val = it->second;
		if (strcmp(key.ToChar(), "Name") == 0)
			name = val;
		else if (strcmp(key.ToChar(), "Value") == 0)
			value = val;
	}
	if (strcmp(element, "PropertyStringString") == 0)
		goto done;
	if (strcmp(element, "PropertyUint32String") == 0)
	{
		if (name.Strlen() != 0 || value.Strlen() != 0)
		{
			cSndStringValue_009425A2 v(value);
			uint32_t id = StringHashKey_009425A2(name.CStr(), false) | 0xff000000;
			sink->SetValue(&id, v);
		}
		goto done;
	}
	if (strcmp(element, "PropertyUint32Uint32") == 0)
	{
		if (!IsNumber_009425A2(value))
			return false;
		if (name.Strlen() != 0 || value.Strlen() != 0)
		{
			cSndUint32Value_009425A2 v(RZStringToULong_009425A2(value.CStr()));
			uint32_t id = StringHashKey_009425A2(name.CStr(), false) | 0xff000000;
			sink->SetValue(&id, v);
		}
		goto done;
	}
	if (strcmp(element, "PropertyUint32Float32") != 0)
		goto done;
	if (!IsNumber_009425A2(value))
		return false;
	if (name.Strlen() != 0 || value.Strlen() != 0)
	{
		cVarStr_009425A2 var(&value);
		float f = var.AsFloat();
		uint32_t id = StringHashKey_009425A2(name.CStr(), false) | 0xff000000;
		sink->SetValue(&id, cSndFloatValue_009425A2(f));
	}
done:
	attrs.clear();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
