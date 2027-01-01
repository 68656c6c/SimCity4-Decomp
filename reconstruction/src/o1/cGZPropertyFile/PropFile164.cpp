// flags: o1
// cGZPropertyFile (inferred name; in the Mac builds cSLTokenRecord, from which the method names are taken where known;
// vtable 0x00AD9A88): a property collection kept as
// a tree (id -> cGZPropertyArray*) and loaded from / saved to a DB serial record, in
// the binary (cGZPropertyRecordIO) or text (cGZPropertyTextIO) format.
// Fields: +8 record, +0xC format id, +0x10 loaded ok, +0x11 text format, +0x12 dirty,
// +0x14 tree.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPropertyHeader.h"
#include "cGZPropertyIter.h"
#include "cIGZPropertyIO.h"
#include "cGZPersistResourceKey.h"

struct cStrCopyB { void *vt; std::string s; uint32_t rc; cStrCopyB(const cIGZString &src); ~cStrCopyB() {} };   // 0x0040AE00

class cGZPropertyArray;

// (inferred) the value stream: slot 1 reads a header, slot 14 writes a header with

class cGZPropertyArray : public cGZPropertyHeader
{
public:
	cGZPropertyArray(cGZPropertyHeader const &header);   // 0x0097F991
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

	virtual bool Set(uint8_t const &value, uint32_t index) = 0;
	virtual bool Set(uint16_t const &value, uint32_t index) = 0;
	virtual bool Set(uint32_t const &value, uint32_t index) = 0;
	virtual bool Set(int32_t const &value, uint32_t index) = 0;
	virtual bool Set(int64_t const &value, uint32_t index) = 0;
	virtual bool Set(float const &value, uint32_t index) = 0;
	virtual bool Set(double const &value, uint32_t index) = 0;
	virtual bool Set(cIGZString const &value, uint32_t index) = 0;
	virtual bool Set(cGZPersistResourceKey const &value, uint32_t index) = 0;

	cRZString name;             // +0x0C
	void *data;                 // +0x20
};

class __declspec(novtable) cGZPropertyArrayD : public cGZPropertyArray
{
public:
	cGZPropertyArrayD(cGZPropertyHeader const &h) : cGZPropertyArray(h) {}
	virtual bool Get(uint8_t &value, uint32_t index);   // 0x0093877E
	virtual bool Get(uint16_t &value, uint32_t index);
	virtual bool Get(uint32_t &value, uint32_t index);
	virtual bool Get(int32_t &value, uint32_t index);
	virtual bool Get(int64_t &value, uint32_t index);
	virtual bool Get(float &value, uint32_t index);
	virtual bool Get(double &value, uint32_t index);
	virtual bool Get(cIGZString &value, uint32_t index);
	virtual bool Get(cGZPersistResourceKey &value, uint32_t index);

	virtual bool Set(uint8_t const &value, uint32_t index);
	virtual bool Set(uint16_t const &value, uint32_t index);
	virtual bool Set(uint32_t const &value, uint32_t index);
	virtual bool Set(int32_t const &value, uint32_t index);
	virtual bool Set(int64_t const &value, uint32_t index);
	virtual bool Set(float const &value, uint32_t index);
	virtual bool Set(double const &value, uint32_t index);
	virtual bool Set(cIGZString const &value, uint32_t index);
	virtual bool Set(cGZPersistResourceKey const &value, uint32_t index);
};

// (the record the collection reads from / writes to: cIGZUnknown, slot 0x25 sets
// the format)
class cIGZPropertyRecord : public cIGZUnknown
{
};

struct cGZPropertyTree
{
	cGZPropertyNode *header;
	uint32_t count;
	cGZPropertyIter begin() { return cGZPropertyIter(header->left); }
	cGZPropertyIter end() { return cGZPropertyIter(header); }
	~cGZPropertyTree();                                       // 0x0097F179
	cGZPropertyNode *lower(const uint32_t *key);              // 0x0098129C
	void erase_one(cGZPropertyIter it);                       // 0x00927CF8
	struct sIns { cGZPropertyNode *node; bool inserted; };
	struct sPair { uint32_t key; cGZPropertyArray *value; };
	sIns insert_unique(const sPair &v);                       // 0x0094950A
	void erase(cGZPropertyIter first, cGZPropertyIter last);   // 0x0097F3F6
};

bool HeaderEq(const cGZPropertyHeader *a, const cGZPropertyHeader *b);   // 0x0097EF5B

#define ARRCLS(N) class cGZPropArr##N : public cGZPropertyArrayD { public: 	cGZPropArr##N(cGZPropertyHeader const &h); 	virtual ~cGZPropArr##N(); 	virtual bool Read(cIGZPropertyIO *io); 	virtual bool Write(cIGZPropertyIO *io); };
ARRCLS(1) ARRCLS(2) ARRCLS(3) ARRCLS(4) ARRCLS(5) ARRCLS(6) ARRCLS(7) ARRCLS(8) ARRCLS(9) ARRCLS(10) ARRCLS(11) ARRCLS(12)

class cGZPropertyFile
{
public:
	cGZPropertyFile();   // 0x0097F410

	bool Find(cGZPropertyHeader const *h, cGZPropertyArray **out);     // 0x0097F1D4
	bool Create(cGZPropertyHeader const *h, cGZPropertyArray **out);   // 0x009805F8
	uint32_t GetFormat(cIGZPropertyRecord *record);                    // 0x0097F074
	bool ReadAll(cIGZPropertyIO *io);                                  // 0x00980AC9
	bool WriteTokensToSerialRecord(cIGZPropertyIO *io);                // 0x00980E3C
	void Close();                                                      // 0x00980F87

	virtual bool Vf0();
	virtual bool Vf1();
	virtual bool Vf2();
	virtual bool InitRead(cIGZPropertyRecord *record, uint32_t format);  // 0x00981052
	virtual bool InitRead(cIGZPropertyRecord *record);                 // 0x009810CD
	virtual bool Vf5();
	virtual bool Vf6();
	virtual bool Vf7();
	virtual bool Vf8();
	virtual bool Vf9();
	virtual bool Vf10();
	virtual bool SetTokenString(cGZPropertyHeader const *h, cIGZString const *name);   // 0x00980F3A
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

	virtual ~cGZPropertyFile();   // (last slot)

	uint32_t field4;                 // +4
	cIGZPropertyRecord *record;      // +8
	uint32_t format;                 // +0xC
	bool ok;                         // +0x10
	bool text;                       // +0x11
	bool dirty;                      // +0x12
	cGZPropertyTree tree;            // +0x14
};

#define SETFN(NAME, T) \
bool cGZPropertyFile::NAME(cGZPropertyHeader const *h, T const *v, uint32_t i) \
{ \
	cGZPropertyArray *a = 0; \
	if (Find(h, &a) || Create(h, &a)) \
		return a->Set(*v, i); \
	return false; \
}

#pragma code_seg(".text$009805F8")
bool cGZPropertyFile::Create(cGZPropertyHeader const *h, cGZPropertyArray **out)
{
	if (h->count == 0)
		return false;
	cGZPropertyTree *t = &tree;
	cGZPropertyNode *n = t->lower((const uint32_t *)h);
	if (n != t->header)
	{
		if (!HeaderEq(*out = n->value, h))
		{
			t->erase_one(cGZPropertyIter(n));
			n = t->header;
		}
	}
	if (n != t->header)
		return false;
	switch (h->type)
	{
	case 1: *out = new cGZPropArr1(*h); break;
	case 9: *out = new cGZPropArr9(*h); break;
	case 2: *out = new cGZPropArr2(*h); break;
	case 10: *out = new cGZPropArr10(*h); break;
	case 3: *out = new cGZPropArr3(*h); break;
	case 4: *out = new cGZPropArr4(*h); break;
	case 11: *out = new cGZPropArr11(*h); break;
	case 6: *out = new cGZPropArr6(*h); break;
	case 5: *out = new cGZPropArr5(*h); break;
	case 12: *out = new cGZPropArr12(*h); break;
	case 7: *out = new cGZPropArr7(*h); break;
	case 8: *out = new cGZPropArr8(*h); break;
	default: return false;
	}
	cGZPropertyTree::sPair p;
	p.key = h->id;
	p.value = *out;
	t->insert_unique(p);
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$00980F3A")
bool cGZPropertyFile::SetTokenString(cGZPropertyHeader const *h, cIGZString const *name)
{
	cGZPropertyArray *a = 0;
	if (Find(h, &a))
	{
		cStrCopyB tmp(*name);
		a->name = *(cRZString *)&tmp;
		return true;
	}
	return false;
}
#pragma code_seg()
