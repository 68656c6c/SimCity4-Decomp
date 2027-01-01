// flags: o1
// Reads a sound track file: everything from the TRAX tag on goes to a new track object, the numbers behind the ENTP tag up to
// the end tag are its parameters, in pairs.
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
	cRZString &operator=(const cRZString &src);   // 0x00424380
	virtual ~cRZString() {}

	void MakeLower();
	void Trim();   // 0x0090E8A6
	cRZString SplitToken(const char *delim, int a, int b);   // 0x0090E98C
	cRZString Right(uint32_t count) const;   // 0x0090F4B3
	cRZString Mid(uint32_t pos, uint32_t count) const;   // 0x0090EA57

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
	virtual cIGZString &Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5_00938D8E { virtual void V0_00938D8E(); std::string s; uint32_t rc; sStrCD5_00938D8E(const char *p); };

void *newSvc_00938D8E(unsigned int n);   // 0x005E55E0
struct cReaderD5_00938D8E
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
	virtual void v6();
	virtual uint32_t GetSize();   // 7
	virtual void v8_00938D8E();
	virtual void Rewind();        // 9
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void Read(void *buf, uint32_t n);   // 14
	virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
	virtual void v21(); virtual void v22(); virtual void v23();
	virtual cIGZString *GetName();   // 24
};
struct cTrackObjD5_00938D8E
{
	cTrackObjD5_00938D8E();   // 0x00938C9C
	virtual void v0();
	virtual void AddRef();     // 1
	virtual void Release();    // 2
	virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
	virtual void SetData(void *buf, uint32_t n);   // 7
	virtual void SetValue(uint32_t id, uint32_t v);   // 8
	virtual void v9();
	virtual void SetName(const cRZString *name);   // 10
	char pad_[0x34];
};
struct cRegistryD5_00938D8E
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
	virtual void v6(); virtual void v7_00938D8E(); virtual void v8_00938D8E(); virtual void v9(); virtual void v10();
	virtual void Add(cTrackObjD5_00938D8E *t);   // 11
};
struct cFwNotifyD5_00938D8E
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
	virtual void v6(); virtual void v7_00938D8E(); virtual void v8_00938D8E();
	virtual void Loaded(const cRZString *key, void *buf, uint32_t n);   // 9
};
struct cFwPtrD5_00938D8E
{
	cFwNotifyD5_00938D8E *p;
	cFwPtrD5_00938D8E &Init();   // 0x00936176
	~cFwPtrD5_00938D8E();        // 0x0093619B
};
struct cKeyStr2D5_00938D8E : public cRZString { cKeyStr2D5_00938D8E(const cIGZString &s); };   // 0x0040AE00

struct cSndMgr3D5_00938D8E
{
	char pad[0x1c];
	cRegistryD5_00938D8E reg;
	bool ParseTrackData(cReaderD5_00938D8E *rd);
};

#pragma code_seg(".text$00938D8E")
bool cSndMgr3D5_00938D8E::ParseTrackData(cReaderD5_00938D8E *rd)
{
	cKeyStr2D5_00938D8E key(*rd->GetName());
	uint32_t size = rd->GetSize();
	uint32_t head;
	rd->Read(&head, 4);
	uint32_t *buf = (uint32_t *)newSvc_00938D8E(size);
	rd->Rewind();
	rd->Read(buf, size);
	uint32_t *p;
	for (p = buf; *p != 0x58415254; p++)
	{
		// codegen-only: both arms are the same, so the test changes nothing; cl merges them. Inferred: the back edge at 00938DF6 goes to
		// the sum buf + size, so the sum is computed again in every round.
		if (p == buf)
		{
			if (p >= (uint32_t *)((char *)buf + size))
				break;
		}
		else
		{
			if (p >= (uint32_t *)((char *)buf + size))
				break;
		}
	}
	cTrackObjD5_00938D8E *t = new cTrackObjD5_00938D8E;
	t->AddRef();
	t->SetName(&key);
	t->SetData(buf, size);
	reg.Add(t);
	t->Release();
	char *c = (char *)buf;
	// codegen-only: both values are the same, so the test changes nothing, and cl removes it. Inferred: the jump at 00938E5C enters the last
	// loop in front of its own sum buf + size, so cl did not know that `end` is the same value.
	char *end = (void *)t != buf ? (char *)buf + size : (char *)buf + size;
	for (; c < end; c++)
		if (*(uint32_t *)c == 0x50544e45)
			break;
	if (c < end)
	{
		uint32_t *q = (uint32_t *)(c + 4);
		while (q < (uint32_t *)((char *)buf + size))
		{
			uint32_t id = *q;
			if (id == 0x544e4545)
				break;
			q++;
			uint32_t v = *q;
			q++;
			t->SetValue(id, v);
		}
	}
	cFwPtrD5_00938D8E fw;
	fw.Init();
	if (fw.p)
		fw.p->Loaded(&key, buf, size);
	return true;
}
#pragma code_seg()
