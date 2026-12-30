// flags: o1
// Methods of a browser-side manager class (vtable 0x00ACCF68; names inferred,
// layout: +8 refcount, +0xC flag, +0x14 lock, +0x1C vector<sEntry94_008F9A92>, +0x28 path).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

class cRZCriticalSection
{
public:
	cRZCriticalSection();
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

extern "C" long __cdecl time(long *t);

struct sPair2_008F9A92
{
	std::string a;
	std::string b;
};
struct sInts16_008F9A92
{
	int v[16];
};
struct sEntry94_008F9A92
{
	sEntry94_008F9A92();
	~sEntry94_008F9A92();
	sEntry94_008F9A92(const sEntry94_008F9A92 &o);
	sEntry94_008F9A92 &operator=(const sEntry94_008F9A92 &o);   // 0x008F88C7

	std::string s0;
	std::vector<sPair2_008F9A92> v;
	std::string s1;
	std::string s2;
	std::string s3;
	std::string s4;
	int i48;
	uint32_t i4c;
	sInts16_008F9A92 arr;
	int i90;
};

struct cBrowserString_008F9A92
{
	uint8_t data[0x14];
	cBrowserString_008F9A92(const char *s);   // 0x00408480 (cRZString's)
	~cBrowserString_008F9A92();               // 0x00414250
};

struct cURL_008F9A92
{
	char data[0xC0];
	cURL_008F9A92(int a);    // 0x00821C60
	~cURL_008F9A92();        // 0x008128A0
};

class cB_008F9A92
{
public:
	cB_008F9A92();
	virtual ~cB_008F9A92();                                     // 0
	virtual bool s1();
	virtual bool Shutdown();                           // 2
	virtual uint32_t AddRef();                         // 3
	virtual uint32_t Release();                        // 4
	virtual void SetFlagC_008F9A92(bool b);                     // 5
	virtual bool GetPath(cRZString *out);              // 6
	virtual bool SetPath(const cRZString *p);          // 7
	virtual void s8_008F9A92();
	virtual void s9_008F9A92();
	virtual bool ClearEntries_008F9A92();                       // 10
	virtual bool s11_008F9A92(cURL_008F9A92 *u, int b);
	virtual bool s12_008F9A92(int a, int b);
	virtual int GetEntries_008F9A92(sEntry94_008F9A92 *out, uint32_t *count);   // 13
	virtual void s14_008F9A92();
	virtual bool s15_008F9A92(cURL_008F9A92 *u, sEntry94_008F9A92 *out, sEntry94_008F9A92 *p);
	virtual bool s16_008F9A92(int a, sEntry94_008F9A92 *out, sEntry94_008F9A92 *p);
	virtual bool RemoveFile_008F9A92();                         // 17
	virtual void s18_008F9A92();
	virtual void s19_008F9A92();

	uint32_t RemoveExpired_008F9A92();   // 0x008F9A07
	uint32_t NextExpiry(uint32_t limit, const std::string *filter);   // 0x008F9A92
	bool FindEntry_008F9A92(cURL_008F9A92 *u, sEntry94_008F9A92 **pp, sEntry94_008F9A92 *p);   // 0x008F6E9A

	bool inited;
	char pad_0xad5[3];
	uint32_t refCount;        // +8
	bool flagC;
	char pad_0xd[0x10 - 0x0d];
	int x10;
	cRZCriticalSection cs;    // +0x14
	std::vector<sEntry94_008F9A92> entries;   // +0x1C
	cBrowserString_008F9A92 path;      // +0x28
};

#define LOOP \
		if (removed < n) \
		{ \
			uint32_t oldest; \
			do \
			{ \
				oldest = (uint32_t)-1; \
				uint32_t count = entries.size(); \
				for (uint32_t i = 0; i < count; i++) \
				{ \
					sEntry94_008F9A92 &e = entries[i]; \
					uint32_t len; \
					if (filter && (len = filter->size()) != 0 && filter->find(e.s3) < len) \
						continue; \
					uint32_t t = e.i4c; \
					if (t == 2) \
						t = now; \
					if (t < oldest) \
						oldest = t; \
				} \
			} while (oldest != (uint32_t)-1); \
		}
#pragma code_seg(".text$008F9A92")
uint32_t cB_008F9A92::NextExpiry(uint32_t limit, const std::string *filter)
{
	uint32_t now = time(0);
	uint32_t removed = RemoveExpired_008F9A92();
	if (removed < limit && !entries.empty())
	{
	limit -= removed;
	if (limit > entries.size())
		limit = entries.size();
	if (removed < limit)
	{
		uint32_t oldest;
		do
		{
			oldest = (uint32_t)-1;
			uint32_t count = entries.size();
			for (uint32_t i = 0; i < count; i++)
			{
				sEntry94_008F9A92 &e = entries[i];
				uint32_t len;
				if (filter && (len = filter->size()) != 0 && filter->find(e.s3) < len)
					continue;
				uint32_t t = e.i4c;
				if (t == 2)
					t = now;
				if (t < oldest)
					oldest = t;
			}
		} while (oldest != (uint32_t)-1);
	}
	}
	return removed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
