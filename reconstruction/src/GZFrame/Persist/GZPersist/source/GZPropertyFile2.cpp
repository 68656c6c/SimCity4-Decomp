// flags: o1
// cGZPropertyFile (vtable 0x00AD9A88) methods in 0x97EF5B-0x97F410 (companion to
// ep1/src/o1/GZPropertyFile.cpp, which has the 0x980xxx half). Names inferred,
// except the methods known from the Mac builds (there the class is cSLTokenRecord).
#include <string.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cGZPropertyHeader.h"
#include "cGZPropertyTree.h"

struct cGZPersistResourceKey { uint32_t type, group, instance; };

class cIGZPropertyIO;

class cGZPropertyArray : public cGZPropertyHeader
{
public:
	virtual ~cGZPropertyArray() {}
	virtual bool Read(cIGZPropertyIO *io) = 0;
	virtual bool Write(cIGZPropertyIO *io) = 0;
	virtual bool Get(uint8_t &value, uint32_t index) = 0;
	virtual bool Get(uint16_t &value, uint32_t index) = 0;
	virtual bool Get(uint32_t &value, uint32_t index) = 0;
	virtual bool Get(int32_t &value, uint32_t index) = 0;
	virtual bool Get(int64_t &value, uint32_t index) = 0;
	virtual bool Get(float &value, uint32_t index) = 0;
	virtual bool Get(double &value, uint32_t index) = 0;
	virtual bool Get(cIGZString &value, uint32_t index) = 0;
	virtual bool Get(cGZPersistResourceKey &value, uint32_t index) = 0;
};

// (inferred) record interface: slot 3 -> object whose slot 3 yields the key,
// slot 13 reads the format, slot 37 sets it
struct cIGZRecKeyHolder
{
	virtual void s0() = 0;
	virtual void s1() = 0;
	virtual void s2() = 0;
	virtual cGZPersistResourceKey *GetKey(cGZPersistResourceKey *tmp) = 0;
};
template<int N> struct RIdx {};
struct RecA
{
	virtual bool QI(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual cIGZRecKeyHolder *GetHolder() = 0;
};
template<int N, class B> struct RF : RF<N - 1, B> { virtual void f(RIdx<N>) = 0; };
template<class B> struct RF<0, B> : B {};
struct RecB : RF<9, RecA> { virtual bool GetFormat(uint32_t *fmt) = 0; };
struct RecC : RF<32, RecB> { virtual bool SetFormat(uint32_t fmt) = 0; };
typedef RecC cIGZPropertyRecord;

extern uint32_t g_formatText;     // 0x00B17A74
extern uint32_t g_formatBinary;   // 0x00B17A78

void RZSTLFree(void *p);   // 0x0090CF63
bool HeaderEq(const cGZPropertyHeader *a, const cGZPropertyHeader *b);   // 0x0097EF5B

class cGZPropertyFile
{
public:
	cGZPropertyFile();   // 0x0097F410

	bool Find(cGZPropertyHeader const *h, cGZPropertyArray **out);     // 0x0097F1D4
	uint32_t GetFormat(cIGZPropertyRecord *record);                    // 0x0097F074

	virtual bool QueryInterface(uint32_t iid, void **out);             // 0x0097EF84
	virtual uint32_t AddRef();
	virtual uint32_t Release();                                        // 0x0097EFA9
	virtual bool InitRead(cIGZPropertyRecord *record, uint32_t format);
	virtual bool InitRead(cIGZPropertyRecord *record);
	virtual bool InitWriteText(cIGZPropertyRecord *record);            // 0x0097F00C
	virtual bool InitWriteBinary(cIGZPropertyRecord *record);          // 0x0097F03E
	virtual bool GetKey(cGZPersistResourceKey *out);                   // 0x0097EFC3
	virtual uint32_t GetCookie();                                      // 0x0097EFFF
	virtual bool IsRecordFormatText();                                 // 0x0097F070
	virtual bool IsTokenAvailable(cGZPropertyHeader const *h);         // 0x0097F218
	virtual bool SetTokenString(cGZPropertyHeader const *h, cIGZString const *name);
	virtual bool GetU8(cGZPropertyHeader const *h, uint8_t *v, uint32_t i);
	virtual bool GetS8(cGZPropertyHeader const *h, int8_t *v, uint32_t i);
	virtual bool GetU16(cGZPropertyHeader const *h, uint16_t *v, uint32_t i);
	virtual bool GetS16(cGZPropertyHeader const *h, int16_t *v, uint32_t i);
	virtual bool GetFieldUint32(cGZPropertyHeader const *h, uint32_t *v, uint32_t i);
	virtual bool GetFieldSint32(cGZPropertyHeader const *h, int32_t *v, uint32_t i);
	virtual bool GetU64(cGZPropertyHeader const *h, uint64_t *v, uint32_t i);
	virtual bool GetS64(cGZPropertyHeader const *h, int64_t *v, uint32_t i);
	virtual bool GetFieldFloat32(cGZPropertyHeader const *h, float *v, uint32_t i);
	virtual bool GetFieldFloat64(cGZPropertyHeader const *h, double *v, uint32_t i);
	virtual bool GetFieldString(cGZPropertyHeader const *h, cIGZString *v, uint32_t i);
	virtual bool GetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey *v, uint32_t i);
	virtual bool SetU8(cGZPropertyHeader const *h, uint8_t const *v, uint32_t i);
	virtual bool SetS8(cGZPropertyHeader const *h, int8_t const *v, uint32_t i);
	virtual bool SetU16(cGZPropertyHeader const *h, uint16_t const *v, uint32_t i);
	virtual bool SetS16(cGZPropertyHeader const *h, int16_t const *v, uint32_t i);
	virtual bool SetFieldUint32(cGZPropertyHeader const *h, uint32_t const *v, uint32_t i);
	virtual bool SetFieldSint32(cGZPropertyHeader const *h, int32_t const *v, uint32_t i);
	virtual bool SetU64(cGZPropertyHeader const *h, uint64_t const *v, uint32_t i);
	virtual bool SetS64(cGZPropertyHeader const *h, int64_t const *v, uint32_t i);
	virtual bool SetFieldFloat32(cGZPropertyHeader const *h, float const *v, uint32_t i);
	virtual bool SetFieldFloat64(cGZPropertyHeader const *h, double const *v, uint32_t i);
	virtual bool SetFieldString(cGZPropertyHeader const *h, cIGZString const *v, uint32_t i);
	virtual bool SetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey const *v, uint32_t i);
	virtual ~cGZPropertyFile();

	uint32_t refCount;               // +4
	cIGZPropertyRecord *record;      // +8
	uint32_t format;                 // +0xC
	bool ok;                         // +0x10
	bool text;                       // +0x11
	bool dirty;                      // +0x12
	cGZPropertyTree tree;            // +0x14
};

#pragma code_seg(".text$0097EF5B")
bool HeaderEq(const cGZPropertyHeader *a, const cGZPropertyHeader *b)
{
	return a->id == b->id && a->type == b->type && a->count == b->count;
}

#pragma code_seg(".text$0097EF84")
bool cGZPropertyFile::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 1 || iid == 0xA2ACE662)
	{
		*out = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$0097EFA9")
uint32_t cGZPropertyFile::Release()
{
	if (refCount > 1)
	{
		--refCount;
		return refCount;
	}
	delete this;
	return 0;
}

#pragma code_seg(".text$0097EFC3")
bool cGZPropertyFile::GetKey(cGZPersistResourceKey *out)
{
	if (record)
	{
		cGZPersistResourceKey tmp;
		cGZPersistResourceKey *p = record->GetHolder()->GetKey(&tmp);
		out->type = p->type;
		out->group = p->group;
		out->instance = p->instance;
		return true;
	}
	return false;
}

#pragma code_seg(".text$0097EFFF")
uint32_t cGZPropertyFile::GetCookie()
{
	if (ok)
		return format;
	return 0;
}

#pragma code_seg(".text$0097F00C")
bool cGZPropertyFile::InitWriteText(cIGZPropertyRecord *rec)
{
	if (ok)
		return false;
	format = g_formatText;
	ok = true;
	dirty = true;
	text = true;
	record = rec;
	rec->AddRef();
	return true;
}

#pragma code_seg(".text$0097F03E")
bool cGZPropertyFile::InitWriteBinary(cIGZPropertyRecord *rec)
{
	if (ok)
		return false;
	format = g_formatBinary;
	ok = true;
	dirty = true;
	text = false;
	record = rec;
	rec->AddRef();
	return true;
}

#pragma code_seg(".text$0097F070")
bool cGZPropertyFile::IsRecordFormatText()
{
	return text;
}

#pragma code_seg(".text$0097F074")
uint32_t cGZPropertyFile::GetFormat(cIGZPropertyRecord *rec)
{
	uint32_t fmt = 0;
	bool r = rec->GetFormat(&fmt);
	return r ? fmt : 0;
}

#pragma code_seg(".text$0097F093")
bool __stdcall SetRecordFormat(cIGZPropertyRecord *rec, uint32_t fmt)
{
	return rec->SetFormat(fmt);
}

#pragma code_seg(".text$0097F123")
void cGZPropertyTree::erase_subtree(cGZPropertyNode *n)
{
	while (n)
	{
		erase_subtree(n->right);
		cGZPropertyNode *y = n->left;
		RZSTLFree(n);
		n = y;
	}
}

#pragma code_seg(".text$0097F150")
void cGZPropertyTree::clear()
{
	if (count)
	{
		erase_subtree(header->parent);
		header->left = header;
		header->parent = 0;
		header->right = header;
		count = 0;
	}
}

#pragma code_seg(".text$0097F179")
cGZPropertyTree::~cGZPropertyTree()
{
	clear();
	if (header)
		RZSTLFree(header);
}

#pragma code_seg(".text$0097F190")
void cGZPropertyTree::erase_range(cGZPropertyIter first, cGZPropertyIter last)
{
	if (first.node == header->left && last.node == header)
		clear();
	else
		while (first.node != last.node)
			erase_one(first++);
}

#pragma code_seg(".text$0097F1D4")
bool cGZPropertyFile::Find(cGZPropertyHeader const *h, cGZPropertyArray **out)
{
	cGZPropertyTree *t = &tree;
	cGZPropertyNode *n = t->lower((const uint32_t *)h);
	if (n != t->header)
	{
		if (HeaderEq(*out = n->value, h))
			return true;
		*out = 0;
	}
	return false;
}

#pragma code_seg(".text$0097F218")
bool cGZPropertyFile::IsTokenAvailable(cGZPropertyHeader const *h)
{
	uint32_t id = h->id;
	cGZPropertyTree *t = &tree;
	cGZPropertyNode *n = t->lower(&id);
	if (n != t->header)
		return HeaderEq(n->value, h);
	return false;
}

#define GETFN(NAME, T) \
bool cGZPropertyFile::NAME(cGZPropertyHeader const *h, T *v, uint32_t i) \
{ \
	cGZPropertyArray *a = 0; \
	if (Find(h, &a)) \
		return a->Get(*v, i); \
	return false; \
}

#pragma code_seg(".text$0097F258")
GETFN(GetU8, uint8_t)
#pragma code_seg(".text$0097F286")
GETFN(GetU16, uint16_t)
#pragma code_seg(".text$0097F2B4")
GETFN(GetFieldUint32, uint32_t)
#pragma code_seg(".text$0097F2E2")
GETFN(GetFieldSint32, int32_t)
#pragma code_seg(".text$0097F310")
GETFN(GetS64, int64_t)
#pragma code_seg(".text$0097F33E")
GETFN(GetFieldFloat32, float)
#pragma code_seg(".text$0097F36C")
GETFN(GetFieldFloat64, double)
#pragma code_seg(".text$0097F39A")
GETFN(GetFieldString, cIGZString)
#pragma code_seg(".text$0097F3C8")
GETFN(GetFieldResKey, cGZPersistResourceKey)

#pragma code_seg(".text$0097F3F6")
void cGZPropertyTree::erase(cGZPropertyIter first, cGZPropertyIter last)
{
	erase_range(first, last);
}

#pragma code_seg(".text$0097F410")
cGZPropertyFile::cGZPropertyFile()
{
	refCount = 0;
	record = 0;
	format = 0;
	ok = false;
	text = false;
	dirty = false;
	tree.init();
}
#pragma code_seg()
