#include <deque>
#include "gzcom.h"

class cIGZString;
class cIGZIStream_006C66F0;
class cIGZOStream_006C66F0 : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8_006C66F0(int8_t value) = 0;
	virtual bool SetUint8(uint8_t value) = 0;                                // +0x14
	virtual bool SetSint16_006C66F0(int16_t value) = 0;
	virtual bool SetUint16(uint16_t value) = 0;                              // +0x1c
	virtual bool SetSint32(int32_t value) = 0;                               // +0x20
	virtual bool SetUint32(uint32_t value) = 0;                              // +0x24
	virtual bool SetSint64_006C66F0(int64_t value) = 0;
	virtual bool SetUint64_006C66F0(uint64_t value) = 0;
	virtual bool SetFloat32(float value) = 0;                                // +0x30
	virtual bool SetFloat64_006C66F0(double value) = 0;
	virtual bool SetRZCharStr_006C66F0(const char *str) = 0;
	virtual bool SetGZStr_006C66F0(const cIGZString &str) = 0;
	virtual bool SetGZSerializable_006C66F0(const cIGZUnknown &data) = 0;
	virtual bool SetVoid_006C66F0(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() = 0;                                             // +0x48
};
class cIGZSerializable_006C66F0 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream_006C66F0 &stream) const = 0;
	virtual bool Read(cIGZIStream_006C66F0 &stream) = 0;
	virtual uint32_t GetGZCLSID() const = 0;
};
class cISC4Lot_006C66F0;
bool WriteObject_006C66F0(cIGZOStream_006C66F0 &stream, const cISC4Lot_006C66F0 *lot);                  // 0x5D99A0
cIGZOStream_006C66F0 &operator<<(cIGZOStream_006C66F0 &stream, bool value);                    // 0x5D9FD0

class cISC4LotDeveloper_006C66F0 : public cIGZUnknown {};
class cIGZMessageTarget2_006C66F0 : public cIGZUnknown {};
class cSC4LotDeveloper_006C66F0 : public cISC4LotDeveloper_006C66F0, public cIGZMessageTarget2_006C66F0, public cIGZSerializable_006C66F0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Write(cIGZOStream_006C66F0 &stream) const;                           // 0x6C66F0
	virtual bool Read(cIGZIStream_006C66F0 &stream);
	virtual uint32_t GetGZCLSID() const;

	typedef std::deque<cISC4Lot_006C66F0 *> LotQueue_006C66F0;
	char pad_0x0c[0x34];
	int32_t field_0x40;                                                      // +0x40
	float field_0x44, field_0x48;                                            // +0x44
	char pad_0x4c[0x18];
	LotQueue_006C66F0 lots;                                                           // +0x64
	LotQueue_006C66F0::iterator currentLot;                                                      // +0x8c
	bool field_0x9c;                                                         // +0x9c
	char pad_0x9d[0xb];
	bool field_0xa8;                                                         // +0xa8
};
#pragma code_seg(".text$006C66F0")
bool cSC4LotDeveloper_006C66F0::Write(cIGZOStream_006C66F0 &stream) const
{
	stream.SetUint16(1);
	stream.SetSint32(field_0x40);
	stream.SetFloat32(field_0x44);
	stream.SetFloat32(field_0x48);
	stream.SetUint32(lots.size());
	for (LotQueue_006C66F0::const_iterator it = lots.begin(), end = lots.end(); it != end; ++it)
		WriteObject_006C66F0(stream, *it);
	stream.SetUint32(LotQueue_006C66F0::const_iterator(currentLot) - lots.begin());
	stream.SetUint8(field_0x9c);
	stream << field_0xa8;
	return !stream.GetError();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
