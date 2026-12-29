// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();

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


class cRZCriticalSection
{
public:
	cRZCriticalSection();   // 0x00930B91
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};
class cRZCriticalSectionHolder
{
public:
	cRZCriticalSectionHolder(cRZCriticalSection &cs);
	~cRZCriticalSectionHolder() { cs.Unlock(); }
private:
	const void *vtable;
	cRZCriticalSection &cs;
};

struct cURL { char data[0xc0]; cURL(int a); ~cURL(); cRZString *Get(); };   // Get: 0x008216C0   // 0x00821C60, 0x008128A0
extern "C" const char *G_B1613C;
extern "C" const char *G_B16140;

extern "C" const char *G_B16138;
struct sAttr { std::string name, value; };
struct sJarRec
{
	std::string name;
	std::vector<sAttr> v;
	char pad_0x18[0x4c - 0x18];
	unsigned expiry;
	char pad_0x50[0x94 - 0x50];
};
extern "C" int __cdecl _stricmp(const char *a, const char *b);

class cJar
{
public:
	virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3(); virtual void j4(); virtual void j5(); virtual void j6();
	virtual void j7(); virtual void j8(); virtual void AddCookie(std::string *s, int a); virtual void j10(); virtual bool BuildHeader(cURL *url, std::string &out); virtual void j12(); virtual void j13();
	virtual void j14(); virtual void j15(); virtual void j16();
	virtual void Expire();     // slot 17 (+0x44)
	char pad4[0xc - 4];
	bool binary;               // +0xc
	char pad_0xd[0x14 - 0xd];
	cRZCriticalSection cs;     // +0x14
	std::vector<sJarRec> items;   // +0x1c
	cRZString path;            // +0x28
	bool FindEntry(cURL *url, sJarRec **e, unsigned pass);   // 0x008F6E9A
	bool Pack(const void *rec, std::string *out);   // 0x008F7752
	bool Load();               // 0x008F9E2B
	bool Save();               // 0x008F7784
};

#pragma code_seg(".text$008F7507")
bool cJar::BuildHeader(cURL *url, std::string &out)
{
	cRZCriticalSectionHolder lock(cs);
	bool versionDone = false;
	out.erase(0, std::string::npos);
	for (unsigned pass = 0; pass < 1000; pass++)
	{
		sJarRec *e;
		if (!FindEntry(url, &e, pass))
			break;
		unsigned n = e->v.size();
		for (unsigned i = 0; i < n; i++)
		{
			sAttr &a = e->v[i];
			const char *name = a.name.c_str();
			if (!_stricmp(name, "comment") || !_stricmp(name, "commenturl") || !_stricmp(name, "discard") || !_stricmp(name, "expires") || !_stricmp(name, "max-age") || !_stricmp(name, "secure"))
				continue;
			if (!_stricmp(name, "version") && versionDone)
				continue;
			if (pass > 0 || i > 0)
				out.append("; ");
			if (!_stricmp(name, "domain"))
				out.push_back('$');
			else if (!_stricmp(name, "path"))
				out.push_back('$');
			else if (!_stricmp(name, "port"))
				out.push_back('$');
			else if (!_stricmp(name, "version"))
			{
				if (out.size() != 0)
				{
					std::string tmp;
					tmp.push_back('$');
					tmp += a.name;
					tmp.push_back('=');
					tmp += a.value;
					tmp.append("; ");
					out.insert(0, tmp);
					out.resize(out.size() - 2, 0);
					continue;
				}
				out.push_back('$');
				versionDone = true;
			}
			out += a.name;
			out.push_back('=');
			out += a.value;
		}
	}
	return out.size() != 0;
}
#pragma code_seg()
