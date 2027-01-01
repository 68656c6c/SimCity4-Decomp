// flags: o1
// cGZPropertyFile_00980AC9 (inferred name; in the Mac builds cSLTokenRecord, from which the method names are taken where known;
// vtable 0x00AD9A88): a property collection kept as
// a tree (id -> cGZPropertyArray_00980AC9*) and loaded from / saved to a DB serial record, in
// the binary (cGZPropertyRecordIO) or text (cGZPropertyTextIO) format.
// Fields: +8 record, +0xC format id, +0x10 loaded ok, +0x11 text format, +0x12 dirty,
// +0x14 tree.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPropertyHeader.h"
#include "cGZPropertyTree.h"
#include "cGZPersistResourceKey.h"

class cGZPropertyArray_00980AC9;

// (inferred) the value stream: slot 1 reads a header, slot 14 writes a header with
// its name
class cIGZPropertyIO_00980AC9
{
public:
	virtual bool Slot0_00980AC9() = 0;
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

class cGZPropertyArray_00980AC9 : public cGZPropertyHeader
{
public:
	cGZPropertyArray_00980AC9(cGZPropertyHeader const &header);   // 0x0097F991
	virtual ~cGZPropertyArray_00980AC9() {}

	virtual bool Read(cIGZPropertyIO_00980AC9 *io) = 0;
	virtual bool Write(cIGZPropertyIO_00980AC9 *io) = 0;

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

// (the record the collection reads from / writes to: cIGZUnknown, slot 0x25 sets
// the format)
class cIGZPropertyRecord_00980AC9 : public cIGZUnknown
{
};

class cGZPropertyFile_00980AC9
{
public:
	cGZPropertyFile_00980AC9();   // 0x0097F410

	bool Find(cGZPropertyHeader const *h, cGZPropertyArray_00980AC9 **out);     // 0x0097F1D4
	bool Create(cGZPropertyHeader const *h, cGZPropertyArray_00980AC9 **out);   // 0x009805F8
	uint32_t GetFormat_00980AC9(cIGZPropertyRecord_00980AC9 *record);                    // 0x0097F074
	bool ReadAll(cIGZPropertyIO_00980AC9 *io);                                  // 0x00980AC9
	bool WriteTokensToSerialRecord(cIGZPropertyIO_00980AC9 *io);                         // 0x00980E3C
	void Close();                                                      // 0x00980F87

	virtual bool Vf0_00980AC9();
	virtual bool Vf1_00980AC9();
	virtual bool Vf2_00980AC9();
	virtual bool InitRead(cIGZPropertyRecord_00980AC9 *record, uint32_t format);         // 0x00981052
	virtual bool InitRead(cIGZPropertyRecord_00980AC9 *record);                 // 0x009810CD
	virtual bool Vf5_00980AC9();
	virtual bool Vf6_00980AC9();
	virtual bool Vf7_00980AC9();
	virtual bool Vf8_00980AC9();
	virtual bool Vf9_00980AC9();
	virtual bool Vf10_00980AC9();
	virtual bool SetTokenString(cGZPropertyHeader const *h, cIGZString const *name);     // 0x00980F3A
	virtual bool GetU8_00980AC9(cGZPropertyHeader const *h, uint8_t *v, uint32_t i);
	virtual bool GetS8_00980AC9(cGZPropertyHeader const *h, int8_t *v, uint32_t i);
	virtual bool GetU16_00980AC9(cGZPropertyHeader const *h, uint16_t *v, uint32_t i);
	virtual bool GetS16_00980AC9(cGZPropertyHeader const *h, int16_t *v, uint32_t i);
	virtual bool GetFieldUint32(cGZPropertyHeader const *h, uint32_t *v, uint32_t i);
	virtual bool GetFieldSint32(cGZPropertyHeader const *h, int32_t *v, uint32_t i);
	virtual bool GetU64_00980AC9(cGZPropertyHeader const *h, uint64_t *v, uint32_t i);
	virtual bool GetS64_00980AC9(cGZPropertyHeader const *h, int64_t *v, uint32_t i);
	virtual bool GetFieldFloat32(cGZPropertyHeader const *h, float *v, uint32_t i);
	virtual bool GetFieldFloat64(cGZPropertyHeader const *h, double *v, uint32_t i);
	virtual bool GetFieldString(cGZPropertyHeader const *h, cIGZString *v, uint32_t i);
	virtual bool GetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey *v, uint32_t i);
	virtual bool SetU8_00980AC9(cGZPropertyHeader const *h, uint8_t const *v, uint32_t i);
	virtual bool SetS8_00980AC9(cGZPropertyHeader const *h, int8_t const *v, uint32_t i);
	virtual bool SetU16_00980AC9(cGZPropertyHeader const *h, uint16_t const *v, uint32_t i);
	virtual bool SetS16_00980AC9(cGZPropertyHeader const *h, int16_t const *v, uint32_t i);
	virtual bool SetFieldUint32(cGZPropertyHeader const *h, uint32_t const *v, uint32_t i);
	virtual bool SetFieldSint32(cGZPropertyHeader const *h, int32_t const *v, uint32_t i);
	virtual bool SetU64_00980AC9(cGZPropertyHeader const *h, uint64_t const *v, uint32_t i);
	virtual bool SetS64_00980AC9(cGZPropertyHeader const *h, int64_t const *v, uint32_t i);
	virtual bool SetFieldFloat32(cGZPropertyHeader const *h, float const *v, uint32_t i);
	virtual bool SetFieldFloat64(cGZPropertyHeader const *h, double const *v, uint32_t i);
	virtual bool SetFieldString(cGZPropertyHeader const *h, cIGZString const *v, uint32_t i);
	virtual bool SetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey const *v, uint32_t i);

	virtual ~cGZPropertyFile_00980AC9();   // (last slot)

	uint32_t field4;                 // +4
	cIGZPropertyRecord_00980AC9 *record;      // +8
	uint32_t format;                 // +0xC
	bool ok;                         // +0x10
	bool text;                       // +0x11
	bool dirty;                      // +0x12
	cGZPropertyTree tree;            // +0x14
};

#define SETFN_UNUSED(NAME, T) \
bool cGZPropertyFile_00980AC9::NAME(cGZPropertyHeader const *h, T const *v, uint32_t i) \
{ \
	cGZPropertyArray_00980AC9 *a = 0; \
	if (Find(h, &a) || Create(h, &a)) \
		return a->Set(*v, i); \
	return false; \
}

#pragma code_seg(".text$00980AC9")
bool cGZPropertyFile_00980AC9::ReadAll(cIGZPropertyIO_00980AC9 *io)
{
	cGZPropertyArray_00980AC9 *array = 0;
	cGZPropertyHeader header;
	bool ok = true;
	for (;;)
	{
		if (ok)
			ok = io->ReadTokenDef(&header);
		if (!ok || header.id == 1)
			break;
		ok = Create(&header, &array);
		if (ok)
			ok = array->Read(io);
	}
	return ok;
}
#pragma code_seg()
