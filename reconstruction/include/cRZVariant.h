#ifndef SC4_CRZVARIANT_H
#define SC4_CRZVARIANT_H
// cRZVariant (0x14 bytes): the framework's cIGZVariant. Vtable 0x00ACECD0; the bodies are in src/o1/cRZVariant/RZVariant.cpp.
// Many As and Ref functions are one body in the program: the linker kept one copy of equal functions. Names of the
// functions that are not virtual are ours, except the Convert functions, which are candidates (Mac build).
#include "cIGZVariant.h"

class cRZString;

#pragma pack(push, 4)   // the 8-byte values lie at +0x04
class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	cRZVariant(const cRZVariant &src);   // 0x00916712
	cRZVariant(const cIGZString &src);   // 0x00915CDE
	cRZVariant(cIGZUnknown *src);   // 0x0091673D
	cRZVariant(const void *values, uint32_t n, uint16_t elementType);   // 0x00915E53
	cRZVariant(bool value);   // 0x00915E8E
	cRZVariant(uint8_t value);   // 0x00915D1D
	cRZVariant(uint16_t value);   // 0x00915D44
	cRZVariant(uint32_t value);   // 0x00915D6D
	cRZVariant(int32_t value);   // 0x00915D94
	cRZVariant(uint64_t value);   // 0x00915DBB
	cRZVariant(int64_t value);   // 0x00915DE3
	cRZVariant(float value);   // 0x00915E0B
	cRZVariant(double value);   // 0x00915E32
	cRZVariant(void *value);   // 0x00915CB7
	virtual ~cRZVariant();   // 0x00915EB5; slot 127 is the deleting destructor 0x009166F0

	cRZVariant &operator=(const cRZVariant &src);   // 0x00915EC0
	cRZVariant &operator=(const cIGZVariant &src);   // 0x009161DB
	bool ToString(cIGZString &dest) const;   // 0x009172A1, where GetValString leads; get_val_String in the Mac build
	static bool ConvertTypes(const cRZVariant &src, cRZVariant &dest);   // 0x00917350
	static bool ConvertToInt64(const cRZVariant &src, cRZVariant &dest);   // 0x00915AA5: to Uint64 or Sint64; probably ConvertToXInt64 in the Mac build
	static bool ConvertToFloat64(const cRZVariant &src, cRZVariant &dest);   // 0x00915B85
	static bool ConvertToString(const cRZVariant &src, cRZString &dest);   // 0x00916EAA
	static bool ConvertFromString(const cRZString &src, cRZVariant &dest);   // 0x009167C5

	// The SetVal functions below lead to these.
	void SetBool(bool value);   // 0x009157B1
	void SetUint8(uint8_t value);   // 0x009157D9
	void SetSint8(int8_t value);   // 0x00915801
	void SetUint16(uint16_t value);   // 0x00915829
	void SetSint16(int16_t value);   // 0x00915853
	void SetUint32(uint32_t value);   // 0x0091587D
	void SetSint32(int32_t value);   // 0x009158A5
	void SetUint64(uint64_t value);   // 0x009158CD
	void SetSint64(int64_t value);   // 0x009158FC
	void SetFloat32(float value);   // 0x0091592B
	void SetFloat64(double value);   // 0x00915953
	void SetChar(char value);   // 0x0091597B
	void SetRZUnicodeChar(wchar_t value);   // 0x009159A3
	void SetRZChar(char value);   // 0x009159CD
	void SetVoidPtr(void *value);   // 0x009159F5
	void SetString(const cIGZString &src);   // 0x00915A1D
	void SetUnknown(cIGZUnknown *src);   // 0x00915A5F
	bool GetUnknown(uint32_t iid, void **dest);   // 0x00915A46

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // slot 0, 0x00914E56
	virtual uint32_t AddRef();   // slot 1, 0x00914E78
	virtual uint32_t Release();   // slot 2, 0x00914E81
	virtual tagRZVariant::Type GetType() const;   // slot 3, 0x005FD600
	virtual uint32_t GetCount() const;   // slot 4, 0x0040CE60
	virtual bool Erase();   // slot 5, 0x00915592
	virtual bool CopyFrom(const cIGZVariant &src);   // slot 6, 0x00916649
	virtual bool CreateCopy(cIGZVariant **dest) const;   // slot 7, 0x00916768
	virtual bool CanGetVal(tagRZVariant::Type valueType) const;   // slot 8, 0x0091559A
	virtual bool GetValBool(bool &dest) const;   // slot 10, 0x009174F6
	virtual bool GetValBool() const;   // slot 9, 0x0091559F
	virtual void SetValBool(bool value);   // slot 11, 0x00916657
	virtual bool GetValUint8(uint8_t &dest) const;   // slot 13, 0x0091754F
	virtual uint8_t GetValUint8() const;   // slot 12, 0x009155B5
	virtual void SetValUint8(uint8_t value);   // slot 14, 0x0091665C
	virtual bool GetValSint8(int8_t &dest) const;   // slot 16, 0x009175A8
	virtual int8_t GetValSint8() const;   // slot 15, 0x009155CB
	virtual void SetValSint8(int8_t value);   // slot 17, 0x00916661
	virtual bool GetValUint16(uint16_t &dest) const;   // slot 19, 0x00917607
	virtual uint16_t GetValUint16() const;   // slot 18, 0x009155E1
	virtual void SetValUint16(uint16_t value);   // slot 20, 0x00916666
	virtual bool GetValSint16(int16_t &dest) const;   // slot 22, 0x00917664
	virtual int16_t GetValSint16() const;   // slot 21, 0x009155F8
	virtual void SetValSint16(int16_t value);   // slot 23, 0x0091666B
	virtual bool GetValUint32(uint32_t &dest) const;   // slot 25, 0x009176C8
	virtual uint32_t GetValUint32() const;   // slot 24, 0x0091560F
	virtual void SetValUint32(uint32_t value);   // slot 26, 0x00916670
	virtual bool GetValSint32(int32_t &dest) const;   // slot 28, 0x00917721
	virtual int32_t GetValSint32() const;   // slot 27, 0x00915625
	virtual void SetValSint32(int32_t value);   // slot 29, 0x00916675
	virtual bool GetValUint64(uint64_t &dest) const;   // slot 31, 0x00917780
	virtual uint64_t GetValUint64() const;   // slot 30, 0x0091563B
	virtual void SetValUint64(uint64_t value);   // slot 32, 0x0091667A
	virtual bool GetValSint64(int64_t &dest) const;   // slot 34, 0x009177E4
	virtual int64_t GetValSint64() const;   // slot 33, 0x00915659
	virtual void SetValSint64(int64_t value);   // slot 35, 0x0091668A
	virtual bool GetValFloat32(float &dest) const;   // slot 37, 0x00917852
	virtual float GetValFloat32() const;   // slot 36, 0x0091567A
	virtual void SetValFloat32(float value);   // slot 38, 0x0091669A
	virtual bool GetValFloat64(double &dest) const;   // slot 40, 0x009178B2
	virtual double GetValFloat64() const;   // slot 39, 0x00915694
	virtual void SetValFloat64(double value);   // slot 41, 0x009166AA
	virtual bool GetValChar(char &dest) const;   // slot 43, 0x00917911
	virtual char GetValChar() const;   // slot 42, 0x009156AF
	virtual void SetValChar(char value);   // slot 44, 0x009166BB
	virtual bool GetValRZUnicodeChar(wchar_t &dest) const;   // slot 46, 0x00917970
	virtual wchar_t GetValRZUnicodeChar() const;   // slot 45, 0x009156C8
	virtual void SetValRZUnicodeChar(wchar_t value);   // slot 47, 0x009166C0
	virtual bool GetValRZChar(char &dest) const;   // slot 49, 0x009179D4
	virtual char GetValRZChar() const;   // slot 48, 0x009156E2
	virtual void SetValRZChar(char value);   // slot 50, 0x009166C5
	virtual bool GetValVoidPtr(void *&dest) const;   // slot 52, 0x00917A33
	virtual void *GetValVoidPtr() const;   // slot 51, 0x009156FB
	virtual void SetValVoidPtr(void *value);   // slot 53, 0x009166CA
	virtual bool CreateValString(cIGZString **dest) const;   // slot 54, 0x00917A8C
	virtual bool GetValString(cIGZString &dest) const;   // slot 55, 0x00917ADB
	virtual void SetValString(const cIGZString &src);   // slot 56, 0x009166CF
	virtual bool GetValVoid(void *dest, uint32_t &size) const;   // slot 57, 0x00915714
	virtual void SetValVoid(const void *src, uint32_t size);   // slot 58, 0x00915743
	virtual bool GetValUnknown(uint32_t iid, void **dest);   // slot 60, 0x00916644
	virtual cIGZUnknown *GetValUnknown();   // slot 59, 0x009157A3
	virtual void SetValUnknown(cIGZUnknown *src);   // slot 61, 0x0091663F
	virtual bool &AsBool();   // slot 63, 0x0060FB50
	virtual bool AsBool() const;   // slot 62, 0x0040CE50
	virtual uint8_t &AsUint8();   // slot 65, 0x0060FB50
	virtual uint8_t AsUint8() const;   // slot 64, 0x0040CE50
	virtual int8_t &AsSint8();   // slot 67, 0x0060FB50
	virtual int8_t AsSint8() const;   // slot 66, 0x0040CE50
	virtual uint16_t &AsUint16();   // slot 69, 0x0060FB50
	virtual uint16_t AsUint16() const;   // slot 68, 0x005FD610
	virtual int16_t &AsSint16();   // slot 71, 0x0060FB50
	virtual int16_t AsSint16() const;   // slot 70, 0x005FD610
	virtual uint32_t &AsUint32();   // slot 73, 0x0060FB50
	virtual uint32_t AsUint32() const;   // slot 72, 0x0060CE80
	virtual int32_t &AsSint32();   // slot 75, 0x0060FB50
	virtual int32_t AsSint32() const;   // slot 74, 0x0060CE80
	virtual uint64_t &AsUint64();   // slot 77, 0x0060FB50
	virtual uint64_t AsUint64() const;   // slot 76, 0x005FD620
	virtual int64_t &AsSint64();   // slot 79, 0x0060FB50
	virtual int64_t AsSint64() const;   // slot 78, 0x005FD620
	virtual float &AsFloat32();   // slot 81, 0x0060FB50
	virtual float AsFloat32() const;   // slot 80, 0x005FD630
	virtual double &AsFloat64();   // slot 83, 0x0060FB50
	virtual double AsFloat64() const;   // slot 82, 0x005FD640
	virtual char &AsChar();   // slot 85, 0x0060FB50
	virtual char AsChar() const;   // slot 84, 0x0040CE50
	virtual wchar_t &AsRZUnicodeChar();   // slot 87, 0x0060FB50
	virtual wchar_t AsRZUnicodeChar() const;   // slot 86, 0x005FD610
	virtual char &AsRZChar();   // slot 89, 0x0060FB50
	virtual char AsRZChar() const;   // slot 88, 0x0040CE50
	virtual void *AsVoidPtr();   // slot 91, 0x0060CE80
	virtual void *AsVoidPtr() const;   // slot 90, 0x0060CE80
	virtual bool *RefBool() const;   // slot 93, 0x0060CE80
	virtual void RefBool(const bool *values, uint32_t count);   // slot 92, 0x00914EE4
	virtual uint8_t *RefUint8() const;   // slot 95, 0x0060CE80
	virtual void RefUint8(const uint8_t *values, uint32_t count);   // slot 94, 0x00914F45
	virtual int8_t *RefSint8() const;   // slot 97, 0x0060CE80
	virtual void RefSint8(const int8_t *values, uint32_t count);   // slot 96, 0x009150F8
	virtual uint16_t *RefUint16() const;   // slot 99, 0x0060CE80
	virtual void RefUint16(const uint16_t *values, uint32_t count);   // slot 98, 0x00914FA6
	virtual int16_t *RefSint16() const;   // slot 101, 0x0060CE80
	virtual void RefSint16(const int16_t *values, uint32_t count);   // slot 100, 0x00915159
	virtual uint32_t *RefUint32() const;   // slot 103, 0x0060CE80
	virtual void RefUint32(const uint32_t *values, uint32_t count);   // slot 102, 0x00915014
	virtual int32_t *RefSint32() const;   // slot 105, 0x0060CE80
	virtual void RefSint32(const int32_t *values, uint32_t count);   // slot 104, 0x009151C7
	virtual uint64_t *RefUint64() const;   // slot 107, 0x0060CE80
	virtual void RefUint64(const uint64_t *values, uint32_t count);   // slot 106, 0x00915086
	virtual int64_t *RefSint64() const;   // slot 109, 0x0060CE80
	virtual void RefSint64(const int64_t *values, uint32_t count);   // slot 108, 0x00915239
	virtual float *RefFloat32() const;   // slot 111, 0x0060CE80
	virtual void RefFloat32(const float *values, uint32_t count);   // slot 110, 0x009152AB
	virtual double *RefFloat64() const;   // slot 113, 0x0060CE80
	virtual void RefFloat64(const double *values, uint32_t count);   // slot 112, 0x0091531D
	virtual char *RefChar() const;   // slot 115, 0x0060CE80
	virtual void RefChar(const char *values, uint32_t count);   // slot 114, 0x0091538F
	virtual wchar_t *RefRZUnicodeChar() const;   // slot 117, 0x0060CE80
	virtual void RefRZUnicodeChar(const wchar_t *values, uint32_t count);   // slot 116, 0x009153F0
	virtual char *RefRZChar() const;   // slot 119, 0x0060CE80
	virtual void RefRZChar(const char *values, uint32_t count);   // slot 118, 0x0091545E
	virtual void **RefVoidPtr() const;   // slot 121, 0x0060CE80
	virtual void RefVoidPtr(void *const *values, uint32_t count);   // slot 120, 0x009154BF
	virtual void *RefVoid() const;   // slot 123, 0x0060CE80
	virtual void RefVoid(const void *values, uint32_t count);   // slot 122, 0x00915531
	virtual cIGZUnknown *RefIGZUnknown() const;   // slot 126, 0x0060CE80
	virtual bool RefIGZUnknown(uint32_t iid, void **out);   // slot 125, 0x00916644
	virtual void RefIGZUnknown(cIGZUnknown *src);   // slot 124, 0x0091663F

protected:
	void Destroy();   // 0x00914EA3

	union
	{
		bool b;
		uint8_t u8;
		int8_t s8;
		uint16_t u16;
		int16_t s16;
		uint32_t u32;
		int32_t s32;
		uint64_t u64;
		int64_t s64;
		float f32;
		double f64;
		char c;
		wchar_t wc;
		void *ptr;
		cIGZUnknown *unk;
	} data;              // +0x04
	uint16_t refCount;   // +0x0C
	uint16_t type;       // +0x0E
	uint32_t count;      // +0x10
};
#pragma pack(pop)

typedef char cRZVariant_has_0x14_bytes[sizeof(cRZVariant) == 0x14 ? 1 : -1];

#endif
