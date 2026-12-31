// flags: game
// Constructor of an input control with one interface pointer, a block of plain state and a caption string (names inferred).
// codegen-only: novtable on cIGZUnknown and cIGZString; without it cl stores a vtable of the base before the string is built.
#define GZ_UNKNOWN_NOVTABLE 1
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cSC4BaseViewInputControl_004BC310
{
public:
	cSC4BaseViewInputControl_004BC310();                      // 0x005FB320
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
protected:
	int field_0x04;
	int field_0x08;
	uint32_t mID;                                    // +0x0c
	int mCursor;                                     // +0x10
	char pad_0x14[0x28 - 0x14];
};

class cIGZListener_004BC310 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};
#include "cRZAutoRefCount.h"

class cCaptionViewInputControl_004BC310 : public cSC4BaseViewInputControl_004BC310, public cIGZListener_004BC310
{
public:
	cCaptionViewInputControl_004BC310();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(void *message);
private:
	cRZAutoRefCount<cIGZUnknown> mObject;                 // +0x2c
	float field_0x30_004BC310;
	float field_0x34_004BC310;
	int field_0x38_004BC310;
	int field_0x3c_004BC310;
	bool field_0x40_004BC310;
	int field_0x44_004BC310, field_0x48_004BC310, field_0x4c_004BC310, field_0x50_004BC310, field_0x54_004BC310, field_0x58_004BC310;
	int field_0x5c_004BC310, field_0x60_004BC310, field_0x64_004BC310, field_0x68_004BC310, field_0x6c_004BC310, field_0x70_004BC310;
	cRZString mText;                                 // +0x74
};

#pragma code_seg(".text$004BC310")
cCaptionViewInputControl_004BC310::cCaptionViewInputControl_004BC310()
	: field_0x30_004BC310(1.0f), field_0x34_004BC310(1.0f), field_0x38_004BC310(-1), field_0x3c_004BC310(-1), field_0x40_004BC310(false),
	  field_0x44_004BC310(0), field_0x48_004BC310(0), field_0x4c_004BC310(0), field_0x50_004BC310(0), field_0x54_004BC310(0), field_0x58_004BC310(0),
	  field_0x5c_004BC310(0), field_0x60_004BC310(0), field_0x64_004BC310(0), field_0x68_004BC310(0), field_0x6c_004BC310(0), field_0x70_004BC310(0)
{
	mCursor = 0;
	mID = 0x69701127;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
