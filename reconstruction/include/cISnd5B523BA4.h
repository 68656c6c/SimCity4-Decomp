#ifndef SC4_CISND5B523BA4_H
#define SC4_CISND5B523BA4_H

#include "gzcom.h"

class cIGZString;

// The parameter block of a sound event. It is the message part of the event: GetParams (0x0096BA27) returns the start of the
// object, whose base is cRZMessage2Standard, so this is cIGZMessage2Standard (cIGZMessage2Standard.h). It is still declared
// here because that header has void * where the callers hand over and read numbers (slots 9, 11, 14, 16, 21, 26).
class cISndParams : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual uint32_t GetData1() = 0;   // +0x24
	virtual void Unused10() = 0;
	virtual void SetP11(uint32_t value) = 0;   // +0x2C
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual uint32_t GetData2() = 0;   // +0x38
	virtual void Unused15() = 0;
	virtual void SetP16(uint32_t value) = 0;   // +0x40
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void SetP21(uint32_t value) = 0;   // +0x54
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void SetP26(uint32_t value) = 0;   // +0x68
	virtual void Unused27() = 0;
	virtual bool GetHasString() = 0;   // +0x70
	virtual bool GetString(uint32_t iid, void **out) = 0;   // +0x74
	virtual void SetP30(cIGZString *text) = 0;   // +0x78
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void SetP33(cIGZUnknown *object) = 0;   // +0x84
};

// the sound event, interface 0x5B523BA4: 7 slots. Its original name is cIGZSndEventStd (vtable 0x00AD7638)
class cISnd5B523BA4 : public cIGZUnknown
{
public:
	virtual bool HasId() = 0;               // +0x0C, 0x00891D96
	virtual uint32_t GetId() = 0;           // +0x10, 0x009D7E63
	virtual void SetId(uint32_t id) = 0;    // +0x14, 0x0096BA02
	virtual cISndParams *GetParams() = 0;   // +0x18, 0x0096BA27
};

#endif
