// flags: o1
// cGZPropertyFile_00980F87 (inferred name; in the Mac builds cSLTokenRecord, from which the method names are taken where known;
// vtable 0x00AD9A88): a property collection kept as
// a tree (id -> cGZPropertyArray*) and loaded from / saved to a DB serial record, in
// the binary (cGZPropertyRecordIO) or text (cGZPropertyTextIO) format.
// Fields: +8 record, +0xC format id, +0x10 loaded ok, +0x11 text format, +0x12 dirty,
// +0x14 tree.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPropertyArray.h"
#include "cGZPropertyArrayD.h"
#include "cGZPropertyIter.h"
#include "cIGZPropertyIO.h"
#include "cGZPersistResourceKey.h"

// (inferred) the value stream: slot 1 reads a header, slot 14 writes a header with

class cGZPropertyArrayUint32_00980F87 : public cGZPropertyArrayD
{
public:
	cGZPropertyArrayUint32_00980F87(cGZPropertyHeader const &header);   // 0x0097FB89
	virtual ~cGZPropertyArrayUint32_00980F87();                         // 0x0097FBE9
	virtual bool Read(cIGZPropertyIO *io);
	virtual bool Write(cIGZPropertyIO *io);                    // 0x0097F0CD
	virtual bool Get(uint32_t &value, uint32_t index);
	virtual bool Set(uint32_t const &value, uint32_t index);
};

// (the record the collection reads from / writes to: cIGZUnknown, slot 0x25 sets
// the format)
class cIGZPropertyRecord_00980F87 : public cIGZUnknown
{
};

extern uint32_t g_formatText_00980F87;     // 0x00B17A74
extern uint32_t g_formatBinary_00980F87;   // 0x00B17A78
extern cGZPropertyHeader g_endHeader_00980F87;   // 0x00AD9964 {1, type 3, count 1}
extern char g_endName_00980F87[];          // 0x00AD9FE4

// the IO objects (16 bytes; constructors out of line)
struct cIoBuf_00980F87
{
	void *vptr;
	char unknown_0x04[12];
	cIoBuf_00980F87 *InitText_00980F87(cIGZPropertyRecord_00980F87 *record);     // 0x0097EE84 (cGZPropertyTextIO)
	cIoBuf_00980F87 *InitRecord_00980F87(cIGZPropertyRecord_00980F87 *record);   // 0x0097EB78 (cGZPropertyRecordIO)
};

bool __stdcall SetRecordFormat_00980F87(cIGZPropertyRecord_00980F87 *record, uint32_t format);   // 0x0097F093

struct cGZPropertyTree_00980F87
{
	cGZPropertyNode *header;
	uint32_t count;
	cGZPropertyIter begin() { return cGZPropertyIter(header->left); }
	cGZPropertyIter end() { return cGZPropertyIter(header); }
	~cGZPropertyTree_00980F87();                                       // 0x0097F179
	void erase(cGZPropertyIter first, cGZPropertyIter last);   // 0x0097F3F6
};

class cGZPropertyFile_00980F87
{
public:
	cGZPropertyFile_00980F87();   // 0x0097F410

	bool Find(cGZPropertyHeader const *h, cGZPropertyArray **out);     // 0x0097F1D4
	bool Create(cGZPropertyHeader const *h, cGZPropertyArray **out);   // 0x009805F8
	uint32_t GetFormat_00980F87(cIGZPropertyRecord_00980F87 *record);                    // 0x0097F074
	bool ReadAll_00980F87(cIGZPropertyIO *io);                                  // 0x00980AC9
	bool WriteTokensToSerialRecord(cIGZPropertyIO *io);                         // 0x00980E3C
	void Close();                                                      // 0x00980F87

	virtual bool Vf0_00980F87();
	virtual bool Vf1_00980F87();
	virtual bool Vf2_00980F87();
	virtual bool InitRead(cIGZPropertyRecord_00980F87 *record, uint32_t format);         // 0x00981052
	virtual bool InitRead(cIGZPropertyRecord_00980F87 *record);                 // 0x009810CD
	virtual bool Vf5_00980F87();
	virtual bool Vf6_00980F87();
	virtual bool Vf7_00980F87();
	virtual bool Vf8_00980F87();
	virtual bool Vf9_00980F87();
	virtual bool Vf10_00980F87();
	virtual bool SetTokenString(cGZPropertyHeader const *h, cIGZString const *name);     // 0x00980F3A
	virtual bool GetU8_00980F87(cGZPropertyHeader const *h, uint8_t *v, uint32_t i);
	virtual bool GetS8_00980F87(cGZPropertyHeader const *h, int8_t *v, uint32_t i);
	virtual bool GetU16_00980F87(cGZPropertyHeader const *h, uint16_t *v, uint32_t i);
	virtual bool GetS16_00980F87(cGZPropertyHeader const *h, int16_t *v, uint32_t i);
	virtual bool GetFieldUint32(cGZPropertyHeader const *h, uint32_t *v, uint32_t i);
	virtual bool GetFieldSint32(cGZPropertyHeader const *h, int32_t *v, uint32_t i);
	virtual bool GetU64_00980F87(cGZPropertyHeader const *h, uint64_t *v, uint32_t i);
	virtual bool GetS64_00980F87(cGZPropertyHeader const *h, int64_t *v, uint32_t i);
	virtual bool GetFieldFloat32(cGZPropertyHeader const *h, float *v, uint32_t i);
	virtual bool GetFieldFloat64(cGZPropertyHeader const *h, double *v, uint32_t i);
	virtual bool GetFieldString(cGZPropertyHeader const *h, cIGZString *v, uint32_t i);
	virtual bool GetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey *v, uint32_t i);
	virtual bool SetU8_00980F87(cGZPropertyHeader const *h, uint8_t const *v, uint32_t i);
	virtual bool SetS8_00980F87(cGZPropertyHeader const *h, int8_t const *v, uint32_t i);
	virtual bool SetU16_00980F87(cGZPropertyHeader const *h, uint16_t const *v, uint32_t i);
	virtual bool SetS16_00980F87(cGZPropertyHeader const *h, int16_t const *v, uint32_t i);
	virtual bool SetFieldUint32(cGZPropertyHeader const *h, uint32_t const *v, uint32_t i);
	virtual bool SetFieldSint32(cGZPropertyHeader const *h, int32_t const *v, uint32_t i);
	virtual bool SetU64_00980F87(cGZPropertyHeader const *h, uint64_t const *v, uint32_t i);
	virtual bool SetS64_00980F87(cGZPropertyHeader const *h, int64_t const *v, uint32_t i);
	virtual bool SetFieldFloat32(cGZPropertyHeader const *h, float const *v, uint32_t i);
	virtual bool SetFieldFloat64(cGZPropertyHeader const *h, double const *v, uint32_t i);
	virtual bool SetFieldString(cGZPropertyHeader const *h, cIGZString const *v, uint32_t i);
	virtual bool SetFieldResKey(cGZPropertyHeader const *h, cGZPersistResourceKey const *v, uint32_t i);

	virtual ~cGZPropertyFile_00980F87();   // (last slot)

	uint32_t field4;                 // +4
	cIGZPropertyRecord_00980F87 *record;      // +8
	uint32_t format;                 // +0xC
	bool ok;                         // +0x10
	bool text;                       // +0x11
	bool dirty;                      // +0x12
	cGZPropertyTree_00980F87 tree;            // +0x14
};

#define SETFN_UNUSED(NAME, T) \
bool cGZPropertyFile_00980F87::NAME(cGZPropertyHeader const *h, T const *v, uint32_t i) \
{ \
	cGZPropertyArray *a = 0; \
	if (Find(h, &a) || Create(h, &a)) \
		return a->Set(*v, i); \
	return false; \
}

struct cTextIoV_00980F87
{
	void *vptr;
	char unknown_0x04[12];
	cTextIoV_00980F87(cIGZPropertyRecord_00980F87 *record);     // 0x0097EE84
};
struct cRecIoV_00980F87
{
	void *vptr;
	char unknown_0x04[12];
	cRecIoV_00980F87(cIGZPropertyRecord_00980F87 *record);   // 0x0097EB78
};
#pragma code_seg(".text$00980F87")
void cGZPropertyFile_00980F87::Close()
{
	if (record)
	{
		if (dirty)
		{
			if (text)
			{
				bool good = SetRecordFormat_00980F87(record, g_formatText_00980F87);
				cTextIoV_00980F87 io(record);
				if (good)
					WriteTokensToSerialRecord((cIGZPropertyIO *)&io);
			}
			else
			{
				bool good = SetRecordFormat_00980F87(record, g_formatBinary_00980F87);
				cRecIoV_00980F87 io(record);
				if (good)
					WriteTokensToSerialRecord((cIGZPropertyIO *)&io);
			}
		}
		record->Release();
		record = 0;
	}
	cGZPropertyNode *node = tree.header->left;
	if (node != tree.header)
	{
		do
		{
			if (node->value)
				delete node->value;
			node = cGZPropertyNode::Increment(node);
		} while (node != tree.header);
	}
	tree.erase(tree.begin(), tree.end());
	ok = false;
}


#pragma code_seg()
