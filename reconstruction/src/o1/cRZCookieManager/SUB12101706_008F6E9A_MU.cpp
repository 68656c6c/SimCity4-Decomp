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

struct cURL_008F6E9A { char data[0xc0]; cURL_008F6E9A(int a); ~cURL_008F6E9A(); cRZString *Get(); cRZString *F823860(); cRZString *F8238D0(); int F8236A0(); int F8216D0(); };   // Get: 0x008216C0   // 0x00821C60, 0x008128A0
extern "C" const char *G_B1613C_008F6E9A;
extern "C" const char *G_B16140_008F6E9A;
extern "C" long __cdecl time(long *t);

extern "C" const char *G_B16138_008F6E9A;
void RZStringToStd_008F6E9A(cRZString *in, std::string *out);   // 0x0090F31B (cdecl)
struct sAttr_008F6E9A { std::string name, value; };
struct sJarRec_008F6E9A
{
	std::string name;
	std::vector<sAttr_008F6E9A> v;
	char pad_0x18[0x30 - 0x18];
	std::string domain;
	std::string path;
	char pad_0x48[0x4c - 0x48];
	unsigned expiry;
	unsigned ports[16];
	int secure;
};
extern "C" long __cdecl time(long *t);

class cJar_008F6E9A
{
public:
	virtual void j0_008F6E9A(); virtual void j1_008F6E9A(); virtual void j2_008F6E9A(); virtual void j3_008F6E9A(); virtual void j4_008F6E9A(); virtual void j5_008F6E9A(); virtual void j6_008F6E9A();
	virtual void j7_008F6E9A(); virtual void j8_008F6E9A(); virtual void AddCookie_008F6E9A(std::string *s, int a); virtual void j10_008F6E9A(); virtual bool BuildHeader_008F6E9A(cURL_008F6E9A *url, std::string &out); virtual void j12_008F6E9A(); virtual void j13_008F6E9A();
	virtual void j14_008F6E9A(); virtual void j15_008F6E9A(); virtual void j16_008F6E9A();
	virtual void Expire_008F6E9A();     // slot 17 (+0x44)
	char pad4[0xc - 4];
	bool binary;               // +0xc
	char pad_0xd[0x14 - 0xd];
	cRZCriticalSection cs;     // +0x14
	std::vector<sJarRec_008F6E9A> items;   // +0x1c
	cRZString path;            // +0x28
	bool FindEntry(cURL_008F6E9A *url, sJarRec_008F6E9A **e, unsigned pass);   // 0x008F6E9A
	bool Pack_008F6E9A(const void *rec, std::string *out);   // 0x008F7752
	bool Load();               // 0x008F9E2B
	bool Save();               // 0x008F7784
};

#pragma code_seg(".text$008F6E9A")
bool cJar_008F6E9A::FindEntry(cURL_008F6E9A *url, sJarRec_008F6E9A **outRec, unsigned nth)
{
    unsigned now = time(0);
    unsigned count = 0;
    unsigned n = items.size();
    for (unsigned i = 0; i < n; i++)
    {
        sJarRec_008F6E9A *r = &items[i];
        if (!(r->expiry > now) && r->expiry != 2)
        {
            continue;
        }
        if (r->secure && url->F8236A0() != 3)
        {
            continue;
        }
        std::string host;
        RZStringToStd_008F6E9A(url->F823860(), &host);
        if (r->domain.size() == 0)
        {
            continue;
        }
        unsigned pos = host.find(r->domain);
        if (pos >= host.size() || pos != host.size() - r->domain.size())
        {
            continue;
        }
        std::string pth;
        RZStringToStd_008F6E9A(url->F8238D0(), &pth);
        if (r->path.size() == 0)
        {
            continue;
        }
        if (pth.find(r->path) != 0)
        {
            continue;
        }
        if (r->ports[0] != 0)
        {
            unsigned port = 0x50;
            if (url->F8216D0())
            {
                port = url->F8216D0();
            }
            unsigned k;
            for (k = 0; k < 16; k++)
            {
                if (r->ports[k] == port)
                    break;
            }
            if (k == 16)
            {
                continue;
            }
        }
        if (count == nth)
        {
            *outRec = &items[i];
            return true;
        }
        count++;
    }
    return false;
}
#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
