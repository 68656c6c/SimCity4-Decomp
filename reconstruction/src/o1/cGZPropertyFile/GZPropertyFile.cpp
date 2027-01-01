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
#include "cGZPersistResourceKey.h"
#include "cGZPropertyHeader.h"
#include "cGZPropertyTree.h"

class cGZPropertyArray;

// (inferred) the value stream: slot 1 reads a header, slot 14 writes a header with
// its name
class cIGZPropertyIO
{
public:
	virtual bool Slot0() = 0;
	virtual bool ReadTokenDef(cGZPropertyHeader *value) = 0;
	virtual bool Read(uint8_t *value) = 0;
	virtual bool Read(int8_t *value) = 0;
	virtual bool Read(uint16_t *value) = 0;
	virtual bool Read(int16_t *value) = 0;
	virtual bool Read(uint32_t *value) = 0;
	virtual bool Read(int32_t *value) = 0;
	virtual bool Read(uint64_t *value) = 0;
	virtual bool Read(int64_t *value) = 0;
	virtual bool Read(float *value) = 0;
	virtual bool Read(double *value) = 0;
	virtual bool Read(cRZString *value) = 0;
	virtual bool Read(cGZPersistResourceKey *value) = 0;
	virtual bool WriteTokenDef(cRZString *name, cGZPropertyHeader *value) = 0;
	virtual bool Write(uint8_t *value) = 0;
	virtual bool Write(int8_t *value) = 0;
	virtual bool Write(uint16_t *value) = 0;
	virtual bool Write(int16_t *value) = 0;
	virtual bool Write(uint32_t *value) = 0;
	virtual bool Write(int32_t *value) = 0;
	virtual bool Write(uint64_t *value) = 0;
	virtual bool Write(int64_t *value) = 0;
	virtual bool Write(float *value) = 0;
	virtual bool Write(double *value) = 0;
	virtual bool Write(cRZString *value) = 0;
	virtual bool Write(cGZPersistResourceKey *value) = 0;
};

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

class cGZPropertyArrayUint32 : public cGZPropertyArrayD
{
public:
	cGZPropertyArrayUint32(cGZPropertyHeader const &header);   // 0x0097FB89
	virtual ~cGZPropertyArrayUint32();                         // 0x0097FBE9
	virtual bool Read(cIGZPropertyIO *io);
	virtual bool Write(cIGZPropertyIO *io);                    // 0x0097F0CD
	virtual bool Get(uint32_t &value, uint32_t index);
	virtual bool Set(uint32_t const &value, uint32_t index);
};

// (the record the collection reads from / writes to: cIGZUnknown, slot 0x25 sets
// the format)
class cIGZPropertyRecord : public cIGZUnknown
{
};

extern uint32_t g_formatText;     // 0x00B17A74
extern uint32_t g_formatBinary;   // 0x00B17A78
extern cGZPropertyHeader g_endHeader;   // 0x00AD9964 {1, type 3, count 1}
extern char g_endName[];          // 0x00AD9FE4

// the IO objects (16 bytes; constructors out of line)
struct cIoBuf
{
	void *vptr;
	char unknown_0x04[12];
	cIoBuf *InitText(cIGZPropertyRecord *record);     // 0x0097EE84 (cGZPropertyTextIO)
	cIoBuf *InitRecord(cIGZPropertyRecord *record);   // 0x0097EB78 (cGZPropertyRecordIO)
};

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

#pragma code_seg(".text$00980801")
SETFN(SetU8, uint8_t)
#pragma code_seg(".text$00980841")
SETFN(SetU16, uint16_t)
#pragma code_seg(".text$00980881")
SETFN(SetFieldUint32, uint32_t)
#pragma code_seg(".text$009808C1")
SETFN(SetFieldSint32, int32_t)
#pragma code_seg(".text$00980901")
SETFN(SetS64, int64_t)
#pragma code_seg(".text$00980941")
SETFN(SetFieldFloat32, float)
#pragma code_seg(".text$00980981")
SETFN(SetFieldFloat64, double)
#pragma code_seg(".text$009809C1")
SETFN(SetFieldString, cIGZString)
#pragma code_seg(".text$00980A01")
SETFN(SetFieldResKey, cGZPersistResourceKey)

#pragma code_seg(".text$00980E3C")
bool cGZPropertyFile::WriteTokensToSerialRecord(cIGZPropertyIO *io)
{
	bool ok = true;
	cGZPropertyNode *node = tree.header->left;
	if (node != tree.header)
	{
		do
		{
			if (!ok)
				goto done;
			{
				cGZPropertyArray *a = node->value;
				cRZString name;
				name = a->name;
				ok = io->WriteTokenDef(&name, a);
				if (ok)
					ok = a->Write(io);
			}
			node = cGZPropertyNode::Increment(node);
		} while (node != tree.header);
		if (!ok)
			goto done;
	}
	{
		cGZPropertyArrayUint32 end(g_endHeader);
		*(uint32_t *)end.data = 0;
		cRZString name(g_endName);
		ok = io->WriteTokenDef(&name, &end);
		if (ok)
			ok = end.cGZPropertyArrayUint32::Write(io);
	}
done:
	return ok;
}

#pragma code_seg(".text$0098103B")
cGZPropertyFile::~cGZPropertyFile()
{
	Close();
}

#pragma code_seg(".text$009810CD")
bool cGZPropertyFile::InitRead(cIGZPropertyRecord *rec)
{
	if (ok)
		return false;
	record = rec;
	rec->AddRef();
	dirty = false;
	uint32_t fmt = GetFormat(rec);
	format = fmt;
	if (fmt)
	{
		cIoBuf io;
		if (fmt == g_formatText)
		{
			text = true;
			io.InitText(rec);
			ok = ReadAll((cIGZPropertyIO *)&io);
		}
		else if (fmt == g_formatBinary)
		{
			text = false;
			io.InitRecord(rec);
			ok = ReadAll((cIGZPropertyIO *)&io);
		}
	}
	if (!ok)
		Close();
	return ok;
}
#pragma code_seg()
